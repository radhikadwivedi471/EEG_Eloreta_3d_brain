#include "SourceEstimator.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>

#include <QCoreApplication> // File ke top par add karein

SourceEstimator::SourceEstimator(BrainHeatmapMaterial *heatmapMaterial) : m_heatmapMaterial(heatmapMaterial) {
    // Dynamic base path nikalna
    QString basePath = QCoreApplication::applicationDirPath();
    
    // Base path ke aage file ka naam add karke load karna
    loadInverseMatrix(basePath + "/inverse_matrix.csv");
    loadSourceCoordinates(basePath + "/source_coordinates.csv");
    
    m_slidingWindow.resize(32);
}

QString SourceEstimator::calculateEEGRegion(const QVector3D& pos) {
    float x = pos.x(), y = pos.y(), z = pos.z();
    QString hemi = (x > 10.0f) ? "Right " : ((x < -10.0f) ? "Left " : "Midline ");
    QString lobe;
    if (y > 35.0f) lobe = "Pre-Frontal (Fp)";
    else if (y > 5.0f) lobe = (std::abs(x) > 45.0f && z < 25.0f) ? "Ant Temporal (F7/8)" : "Frontal (F)";
    else if (y > -35.0f) lobe = (std::abs(x) > 45.0f && z < 25.0f) ? "Mid Temporal (T3/4)" : "Central (C)";
    else if (y > -70.0f) lobe = (std::abs(x) > 45.0f && z < 25.0f) ? "Post Temporal (T5/6)" : "Parietal (P)";
    else lobe = "Occipital (O)";
    return hemi + lobe;
}

void SourceEstimator::processEEGData(const QVector<float>& eegData) {
    if (eegData.size() != 32 || m_inverseMatrix.empty() || m_positions.empty() || !m_heatmapMaterial) return;

    for (int i = 0; i < 32; ++i) {
        m_slidingWindow[i].push_back(eegData[i]);
        if (m_slidingWindow[i].size() > 250) m_slidingWindow[i].pop_front();
    }

    m_samplesSinceUpdate++;
    if (m_samplesSinceUpdate < 16) return;
    if (m_slidingWindow[0].size() < 250) return; 
    m_samplesSinceUpdate = 0;

    QVector<float> channelPower(32, 0.0f);
    for (int c = 0; c < 32; ++c) {
        float sumSquares = 0.0f;
        for (float val : m_slidingWindow[c]) sumSquares += (val * val);
        channelPower[c] = std::sqrt(sumSquares / 250.0f);
    }

    int numVertices = std::min((int)m_inverseMatrix.size(), (int)m_positions.size());
    std::vector<std::pair<float, QVector3D>> activePoints;
    activePoints.reserve(numVertices);
    
    float currentMax = 0.0f;
    float totalPower = 0.0f;

    for (int v = 0; v < numVertices; ++v) {
        float activation = 0.0f;
        int limit = std::min(32, (int)m_inverseMatrix[v].size());
        for (int c = 0; c < limit; ++c) {
            activation += std::abs(m_inverseMatrix[v][c]) * channelPower[c];
        }
        
        totalPower += activation;
        if (activation > currentMax) currentMax = activation;
        activePoints.push_back({activation, m_positions[v]});
    }

    // Sends the total average energy to the Time-Amplitude graph
    emit globalPowerUpdated((double)(totalPower / std::max(1, (int)activePoints.size())));

    if (currentMax > m_historicalMax) m_historicalMax = (m_historicalMax * 0.90f) + (currentMax * 0.10f);
    else m_historicalMax *= 0.995f; 

    generateActivationInfo(activePoints, m_historicalMax);

    int numToSort = std::min(BrainHeatmapMaterial::MAX_SOURCES, (int)activePoints.size());
    std::partial_sort(activePoints.begin(), activePoints.begin() + numToSort, activePoints.end(),
        [](const std::pair<float, QVector3D>& a, const std::pair<float, QVector3D>& b) { return a.first > b.first; });

    m_heatmapMaterial->updateSources(activePoints, m_historicalMax);
}

void SourceEstimator::generateActivationInfo(const std::vector<std::pair<float, QVector3D>>& activePoints, float currentMax) {
    std::map<QString, float> frameRegionMax;
    for (const auto& point : activePoints) {
        QString region = calculateEEGRegion(point.second);
        if (point.first > frameRegionMax[region]) frameRegionMax[region] = point.first;
    }
    for (auto it = m_smoothedRegions.begin(); it != m_smoothedRegions.end(); ) {
        it->second *= 0.90f; 
        if (it->second < 0.01f) it = m_smoothedRegions.erase(it); else ++it;
    }
    for (const auto& pair : frameRegionMax) {
        m_smoothedRegions[pair.first] = (m_smoothedRegions[pair.first] * 0.95f) + (pair.second * 0.05f);
    }
    std::vector<std::pair<QString, float>> sortedRegions(m_smoothedRegions.begin(), m_smoothedRegions.end());
    std::sort(sortedRegions.begin(), sortedRegions.end(), [](const std::pair<QString, float>& a, const std::pair<QString, float>& b) { return a.second > b.second; });

    QString html = "<table width='100%' style='color: #e0e0e0; font-family: sans-serif; font-size: 13px;'>";
    html += "<tr><th align='left' style='color: #ffffff; padding-bottom: 10px; border-bottom: 1px solid #2a2e3d;'>Cortical Region (Power)</th>";
    html += "<th align='right' style='color: #ffffff; padding-bottom: 10px; border-bottom: 1px solid #2a2e3d;'>Intensity</th></tr>";
    int displayCount = std::min(12, (int)sortedRegions.size());
    for (int i = 0; i < displayCount; ++i) {
        float act = sortedRegions[i].second;
        float normalized = (currentMax > 0.0001f) ? (act / currentMax) * 100.0f : 0.0f;
        if (normalized < 15.0f) continue;
        QString color = (normalized > 85.0f) ? "#ff4444" : (normalized > 60.0f) ? "#ffaa00" : "#00e5ff";
        html += QString("<tr><td align='left' style='padding: 6px 0px;'>%1</td>").arg(sortedRegions[i].first);
        html += QString("<td align='right' style='color: %1; font-weight: bold;'>%2%</td></tr>").arg(color).arg((int)normalized);
    }
    html += "</table>";
    emit topRegionsUpdated(html);
}

void SourceEstimator::loadInverseMatrix(const QString& filepath) {
    std::ifstream file(filepath.toStdString());
    if (!file.is_open()) return;
    std::string line;
    while (std::getline(file, line)) {
        std::vector<float> row; std::stringstream ss(line); std::string cell;
        while (std::getline(ss, cell, ',')) row.push_back(std::stof(cell));
        m_inverseMatrix.push_back(row);
    }
    if (!m_inverseMatrix.empty() && m_inverseMatrix.size() < m_inverseMatrix[0].size()) {
        std::vector<std::vector<float>> transposed(m_inverseMatrix[0].size(), std::vector<float>(m_inverseMatrix.size()));
        for (size_t r = 0; r < m_inverseMatrix.size(); ++r) 
            for (size_t c = 0; c < m_inverseMatrix[0].size(); ++c) transposed[c][r] = m_inverseMatrix[r][c];
        m_inverseMatrix = transposed;
    }
}
void SourceEstimator::loadSourceCoordinates(const QString& filepath) {
    std::ifstream file(filepath.toStdString());
    if (!file.is_open()) return;
    std::string line; bool isFirst = true;
    while (std::getline(file, line)) {
        if (isFirst) { isFirst = false; if (line.find('x') != std::string::npos || line.find('X') != std::string::npos) continue; }
        std::stringstream ss(line); std::string cell; std::vector<float> coords;
        while (std::getline(ss, cell, ',')) { try { coords.push_back(std::stof(cell)); } catch(...) {} }
        if (coords.size() >= 3) m_positions.push_back(QVector3D(coords[0] * 1000.0f, coords[1] * 1000.0f, coords[2] * 1000.0f));
    }
}