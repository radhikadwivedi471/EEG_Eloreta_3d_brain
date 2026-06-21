import mne
import numpy as np
import pandas as pd
import os
from scipy.spatial import KDTree
from mne.minimum_norm import make_inverse_operator, apply_inverse

# ==============================================================================
# Helper Function: Load 3D Mesh Vertices from .obj
# ==============================================================================
def load_obj_vertices(filepath):
    print(f"Loading 3D mesh from {filepath}...")
    vertices = []
    with open(filepath, 'r') as f:
        for line in f:
            if line.startswith('v '):
                parts = line.strip().split()
                # Divide by 1000 to convert mm to meters (to match MNE scale)
                vertices.append([float(parts[1])/1000.0, float(parts[2])/1000.0, float(parts[3])/1000.0])
    return np.array(vertices)

# ==============================================================================
# 1. Define the Virtual Headset (Device Independent)
# ==============================================================================
ch_names = [
    'Fp1', 'Fz', 'F3', 'F7', 'FT9', 'FC5', 'FC1', 'C3', 
    'T7', 'TP9', 'CP5', 'CP1', 'Pz', 'P3', 'P7', 'O1', 
    'Oz', 'O2', 'P4', 'P8', 'TP10', 'CP6', 'CP2', 'Cz', 
    'C4', 'T8', 'FT10', 'FC6', 'FC2', 'F4', 'F8', 'Fp2'
]
n_channels = len(ch_names)

print(f"Creating virtual EEG headset with {n_channels} channels...")
info = mne.create_info(ch_names=ch_names, sfreq=500.0, ch_types='eeg')

dummy_data = np.zeros((n_channels, 100))
raw = mne.io.RawArray(dummy_data, info)

montage = mne.channels.make_standard_montage('standard_1005')

# ==============================================================================
# 🚀 FIX 1: EXPLICIT Z-AXIS OVERRIDE (Forcing FP1/FP2 to Upper Forehead)
# ==============================================================================
# BEM Model naturally snaps Fp1/Fp2 to the orbital roof (concave/eyes).
# By lifting their raw coordinates by 4.0 cm BEFORE projection, we force 
# the shortest-distance algorithm to snap them to the upper convex forehead.
pos = montage.get_positions()
ch_pos = pos['ch_pos']

if 'Fp1' in ch_pos: ch_pos['Fp1'][2] += 0.040  # Lift 4.0 cm UP
if 'Fp2' in ch_pos: ch_pos['Fp2'][2] += 0.040  # Lift 4.0 cm UP
if 'Fz'  in ch_pos: ch_pos['Fz'][2]  += 0.020  # Lift Fz 2.0 cm UP to clear fissure
if 'F3'  in ch_pos: ch_pos['F3'][2]  += 0.015  # Lift F3 1.5 cm UP
if 'F4'  in ch_pos: ch_pos['F4'][2]  += 0.015  # Lift F4 1.5 cm UP

new_montage = mne.channels.make_dig_montage(
    ch_pos=ch_pos, 
    nasion=pos['nasion'], lpa=pos['lpa'], rpa=pos['rpa'], 
    coord_frame=pos['coord_frame']
)
raw.set_montage(new_montage, match_case=False)
# ==============================================================================

raw.set_eeg_reference('average', projection=True)
info = raw.info

# ==============================================================================
# 2. Setup the Universal Brain (fsaverage)
# ==============================================================================
print("\nDownloading/Loading fsaverage universal brain template...")
fs_dir = mne.datasets.fetch_fsaverage(verbose=False)
subjects_dir = os.path.dirname(fs_dir)

print("Creating Source Space (oct6 = exactly 8196 vertices)...")
src = mne.setup_source_space('fsaverage', spacing='oct6', add_dist='patch', subjects_dir=subjects_dir)

print("Creating 3-layer biological head model (BEM)...")
model = mne.make_bem_model(subject='fsaverage', ico=4, conductivity=(0.3, 0.006, 0.3), subjects_dir=subjects_dir)
bem = mne.make_bem_solution(model)

# ==============================================================================
# 3. Compute Forward & Inverse Solutions
# ==============================================================================
print("\nSimulating electrical signal propagation (Forward Solution)...")
fwd = mne.make_forward_solution(info, trans='fsaverage', src=src, bem=bem, eeg=True, meg=False)

print("Applying Ad-Hoc Covariance...")
cov = mne.make_ad_hoc_cov(info)

print("Creating Inverse Operator...")
inv = make_inverse_operator(info, fwd, cov, loose=0.2, depth=None)

# ==============================================================================
# 4. Extract the Spatial Filter
# ==============================================================================
print(f"\nExtracting exact LORETA weights using {n_channels}x{n_channels} Identity Matrix...")
identity_matrix = np.eye(n_channels)
dummy_evoked = mne.EvokedArray(identity_matrix, info)

stc = apply_inverse(dummy_evoked, inv, method='eLORETA', pick_ori='normal')
true_weights = stc.data
print(f"-> SUCCESS! Matrix Shape: {true_weights.shape}")

# ==============================================================================
# 5. SCIENTIFIC FIX: High-Clearance Cortical Extrusion & Mapping
# ==============================================================================
print("\nProjecting MNE deep sources to physical .obj Pial surface...")

coords_lh_mne = src[0]['rr'][src[0]['vertno']]
coords_rh_mne = src[1]['rr'][src[1]['vertno']]

normals_lh_mne = src[0]['nn'][src[0]['vertno']]
normals_rh_mne = src[1]['nn'][src[1]['vertno']]

# 🚀 FIX 2: Increased extrusion from 15mm to 22mm
# This completely pulls the coordinates out of the deep central fissure
extrusion_dist = 0.022 
coords_lh_mne += normals_lh_mne * extrusion_dist
coords_rh_mne += normals_rh_mne * extrusion_dist

try:
    lh_obj_vertices = load_obj_vertices('lh.pial.obj')
    rh_obj_vertices = load_obj_vertices('rh.pial.obj')

    tree_lh = KDTree(lh_obj_vertices)
    tree_rh = KDTree(rh_obj_vertices)

    _, indices_lh = tree_lh.query(coords_lh_mne)
    _, indices_rh = tree_rh.query(coords_rh_mne)

    coords_lh_mapped = lh_obj_vertices[indices_lh]
    coords_rh_mapped = rh_obj_vertices[indices_rh]
    
    coords = np.vstack((coords_lh_mapped, coords_rh_mapped))
    print("✅ KD-Tree Surface Extrusion Mapping Complete!")
except FileNotFoundError:
    print("⚠️ ERROR: 'lh.pial.obj' or 'rh.pial.obj' not found! Using raw coords.")
    coords = np.vstack((coords_lh_mne, coords_rh_mne))

# ==============================================================================
# 6. Export to CSV for C++
# ==============================================================================
print("\nExporting inverse_matrix.csv...")
pd.DataFrame(true_weights).to_csv('inverse_matrix.csv', index=False, header=False)

print("Exporting source_coordinates.csv...")
pd.DataFrame(coords, columns=['x', 'y', 'z']).to_csv('source_coordinates.csv', index=False)

print("\n🎉 Done! Fp1/Fp2 forced to Convex Forehead. Fz Extruded.")