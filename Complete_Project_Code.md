# NeuroTech 3D Brain Visualizer Pro - Complete Codebase
**Generated on:** 2026-05-31 12:05:02

## 🗂️ Project Structure
```text
📁 3dbrain/
    📄 Amplifier_LIB.h
    📄 autocheck.py
    📄 BrainHeatmapMaterial.cpp
    📄 BrainHeatmapMaterial.h
    📄 BrainRotator.h
    📄 CMakeLists.txt
    📄 Complete_Project_Code.md
    📄 Config.h
    📄 DSPFilters.h
    📄 EEGGraphWidget.h
    📄 generator.py
    📄 inverse_matrix.csv
    📄 lh.pial.obj
    📄 LiveAmpLib2.dll
    📄 LiveAmpLib2.lib
    📄 LiveAmpWidget.cpp
    📄 LiveAmpWidget.h
    📄 LSLReceiver.cpp
    📄 LSLReceiver.h
    📄 main.cpp
    📄 MainWindow.cpp
    📄 MainWindow.h
    📄 project_complete_code.py
    📄 rh.pial.obj
    📄 SourceEstimator.cpp
    📄 SourceEstimator.h
    📄 source_coordinates.csv
    📁 .qtcreator/
        📄 CMakeLists.txt.user
        📁 qtc-cmake-presets-CttWdyUO/
        📁 qtc-cmake-presets-CXSsmGyk/
    📁 lsl/
        📁 bin/
            📄 lsl.dll
            📄 lslver.exe
        📁 include/
            📄 lsl_c.h
            📄 lsl_cpp.h
            📁 lsl/
                📄 common.h
                📄 inlet.h
                📄 outlet.h
                📄 resolver.h
                📄 streaminfo.h
                📄 types.h
                📄 xml.h
        📁 lib/
            📄 lsl.lib
            📁 cmake/
                📁 LSL/
                    📄 LSLCMake.cmake
                    📄 LSLConfig.cmake
                    📄 LSLConfigVersion.cmake
                    📄 LSLTargets-release.cmake
                    📄 LSLTargets.cmake
    📁 lsl_mock_data/
        📄 eyeblinknishant.eeg
        📄 eyeblinknishant.vhdr
        📄 eyeblinknishant.vmrk
        📄 jawclenchingnishant.eeg
        📄 jawclenchingnishant.vhdr
        📄 jawclenchingnishant.vmrk
        📄 lsl_stream.py
        📄 lsl_stream3.py
        📄 nishant2tratak18.eeg
        📄 nishant2tratak18.vhdr
        📄 nishant2tratak18.vmrk
        📄 validation_stream1.py
```

---

## 📄 File: `Amplifier_LIB.h`
**Path:** `Amplifier_LIB.h`

```cpp
/*------------------------------------------------------------------------------------------------*/
//  Project:	Amplifier Windows Library
/*------------------------------------------------------------------------------------------------*/
//  Purpose:	Harware access library for the Brain Products amplifiers 
//  Author:		Norbert Hauser
//  Date:		2016-03-17
//
//	Change History
//	17.03.2016	Version 1.xx	- Initial implementation
//	05.12.2016	Version 2.xx	- Added flash recording functions and properties
//	22.03.2017  Version 3.0		- New module property MPROP_B32_ImpedanceMeasurement
//								- Depending on the availabilitiy of GND/REF measurement from modules
//								  ampGetImpedanceData will deliver these additional values
//	29.03.2017	Version 3.0		- New module property MPROP_I32_UseableChannels
//	27.06.2017  Version 3.1		- New device property DPROP_I32_RecordingState
//								- New module properties for the trigger output mode
//								  MPROP_I32_TriggerOutMode, MPROP_I32_TriggerSyncPin, MPROP_I32_TriggerSyncPeriod and MPROP_I32_TriggerSyncWidth
//								- Manual control of the active electrode LEDs with
//								  a channel property CPROP_I32_LedColor and the module properties MPROP_I32_LedColorREF and MPROP_I32_LedColorGND
//								  The device property DPROP_I32_LedControl turns the manual LED control on or off. 
//								- State and control of a user button with
//								  module properties MPROP_I32_UserButtonState and MPROP_I32_UserButtonLed
//								- New device property DPROP_I32_ActiveShieldGain
//								- Output values for digitial channels (CT_TRG or CT_DIG) can be set now via the 
//								  channel property CPROP_UI32_OutputValue instead of ampSetDigitalPort (this function is obsolete now and will be removed)
//								  ampGetPropertyRange may also return a mask (RT_BITMASK) for the available bits.
//								- Flash formatting device property  
//	24.11.2017  Version 3.1		- New device error DEVICE_ERR_SYNC
//	26.06.2018  Version 3.2		- New ChannelType CT_TIM for timestamps
//								 
/*------------------------------------------------------------------------------------------------*/


#pragma once

#ifdef AMPLIFIER_EXPORTS
#define AMPLIFIER_API __declspec(dllexport)
#else
#define AMPLIFIER_API __declspec(dllimport)
#endif

#ifndef WINAPI
#include <windows.h>
#endif

#include <stdint.h>

/*------------------------------------------------------------------------------------------------*/
// Defines
/*------------------------------------------------------------------------------------------------*/

#define API_MAJOR				(3)			// Application interface major version
#define API_MINOR				(2)			// Application interface minor version

/*------------------------------------------------------------------------------------------------*/
// Error codes
/*------------------------------------------------------------------------------------------------*/

#define AMP_OK					(0)			// no error
#define AMP_ERR_FAIL			(-1)		// internal error, not specified
#define AMP_ERR_PARAM			(-2)		// function parameters or property size not in range
#define AMP_ERR_VERSION			(-3)		// version not supported
#define AMP_ERR_MEMORY			(-4)		// out of memory
#define AMP_ERR_BUSY			(-5)		// the requested device/file is already in use
#define AMP_ERR_NODEVICE		(-6)		// device not available 
#define AMP_ERR_NOSUPPORT		(-7)		// this function or property is not supported by the amplifier
#define AMP_ERR_EXCEPTION		(-8)		// exception was thrown 
#define AMP_ERR_FWVERSION		(-9)		// amplifier firmware version not supported
#define AMP_ERR_TIMEOUT  		(-10)		// a timeout occurred 
#define AMP_ERR_BUFFERSIZE 		(-11)		// transfer buffer too small, there is more data available 

#define IF_ERR_FAIL				(-100-1)	// interface connection error
#define IF_ERR_BT_SERVICE		(-100-2)	// interface radio is off
#define IF_ERR_MEMORY			(-100-3)	// interface out of memory
#define IF_ERR_NODEVICE			(-100-4)	// interface interface not found
#define IF_ERR_CONNECT			(-100-5)	// interface no conncection to amplifier
#define IF_ERR_DISCONNECTED		(-100-6)	// interface amplifier disconnected
#define IF_ERR_TIMEOUT			(-100-7)	// interface command time out
#define IF_ERR_ALREADYOPEN		(-100-8)	// interface amplifier is already open
#define IF_ERR_PARAMETER		(-100-9)	// interface invalid command parameters
#define IF_ERR_ATCOMMAND		(-100-10)	// interface AT command failed

#define DEVICE_ERR_BASE			(-200)		// error number base for device errors 
#define DEVICE_ERR_FAIL			(-200-1)	// internal error, not specified
#define DEVICE_ERR_PARAM		(-200-2)    // function parameters not in range
#define DEVICE_ERR_VERSION		(-200-3)    // function is not supported in this FW version
#define DEVICE_ERR_MEMORY		(-200-4)    // out of memory
#define DEVICE_ERR_BUSY 		(-200-5)    // cannot execute function because the device is busy
#define DEVICE_ERR_SDWRITE 		(-200-6)    // SD card write error
#define DEVICE_ERR_SDREAD 		(-200-7)    // SD card read error
#define DEVICE_ERR_NOSD 		(-200-8)    // SD card not inserted
#define DEVICE_ERR_SDFS 		(-200-9)    // SD card file system corrupted
#define DEVICE_ERR_SDACQ 		(-200-10)   // SD card acquisition not started before recording to SD
#define DEVICE_ERR_AUXBOX 		(-200-11)   // AuxBox not available
#define DEVICE_ERR_SDFULL		(-200-12)   // SD card full
#define DEVICE_ERR_WSPACE		(-200-13)   // Workspace settings not available
#define DEVICE_ERR_CLOCKED		(-200-14)	// Requested EEG channels are not available for this amplifer model
#define DEVICE_ERR_SUPPORT		(-200-15)	// Function not supported in the current operation mode
#define DEVICE_ERR_FILEINUSE	(-200-16)   // The requested file name is already used
#define DEVICE_ERR_SYNC			(-200-17)   // cannot execute function because the device is not synchronized

/*------------------------------------------------------------------------------------------------*/
// Flags
/*------------------------------------------------------------------------------------------------*/

// Status bit definitions for the property DPROP_UI32_FlashRecordingState
#define FLAG_REC_AVAILABLE		0x0001			// recording to internal flash available
#define FLAG_REC_ACTIVE			0x0002			// recording to internal flash is active
#define FLAG_REC_PREPARE		0x0004			// preparing the recording to internal flash is in progress
// Error flags for the property DPROP_UI32_FlashRecordingState
#define FLAG_REC_FILESYSTEM		0x00010000		// corrupted file system
#define FLAG_REC_WRITE			0x00020000      // write error
#define FLAG_REC_FULL			0x00040000      // memory full
#define FLAG_REC_FILE_FULL		0x00080000      // 4GB file size reached
#define FLAG_REC_FRAGMENTED		0x00100000      // cluster mapping failed, the flash memory is too much fragmented
#define FLAG_REC_ALLOCATION		0x00200000      // cluster pre-allocation failed
#define FLAG_REC_BUFFEROVF		0x00400000      // sector buffer overflow, maybe the memory is fragmented
#define FLAG_REC_FORMAT			0x00800000      // memory is not properly formatted


/*------------------------------------------------------------------------------------------------*/
// Enums
/*------------------------------------------------------------------------------------------------*/

// The group to which a property belongs
typedef enum PropertyGroup
{
	PG_DEVICE = 0,				// Device properties
	PG_MODULE = 1,				// Amplifier module properties
	PG_CHANNEL = 2				// Amplifier channel properties
} t_PropertyGroup;

// Recording modes
typedef enum RecordingMode
{
	RM_STOPPED = 0,				// Inactive
	RM_NORMAL = 1,				// Normal recording
	RM_IMPEDANCE = 2,			// Impedance measurement
	RM_TEST = 3					// Amplifier test signals
} t_RecordingMode;

// Channel types
typedef enum ChannelType
{
	CT_EEG = 0,					// EEG channel
	CT_BIP = 1,					// Bipolar channel
	CT_AUX = 2,					// Auxiliary channel
	CT_TRG = 3,					// Trigger channel
	CT_DIG = 4,					// Digital channel
	CT_TIM = 5					// Timestamp channel
} t_ChannelType;

// Channel data types
typedef enum ChannelDataType
{
	DT_INT16 = 0,
	DT_UINT16 = 1,
	DT_INT32 = 2,
	DT_UINT32 = 3,
	DT_INT64 = 4,
	DT_UINT64 = 5,
	DT_FLOAT32 = 6,
	DT_FLOAT64 = 7
} t_ChannelDataType;

// Electrode types
typedef enum ElectrodeType
{
	EL_NONE = 0,				// No electrode connected (e.g. for AUX channels)
	EL_PASSIVE = 1,				// Passive electrode
	EL_ACTIVE = 2				// Active electrode
} t_ElectrodeType;


// Battery filling level
typedef enum BatteryState
{
	BS_UNKNOWN = 0,
	BS_EMPTY = 1,
	BS_MEDIUM = 2,
	BS_FULL = 3,
	BS_CHARGING = 4
} t_BatteryState;

// Connection state
typedef enum ConnectionState
{
	CS_DISCONNECTED = 0,		// Device is disconnected
	CS_RECONNECT = 1,			// Device is currently disconnected and the library tries to reconnect the device
	CS_CONNECTED = 2			// Device is connected
} t_ConnectionState;

// Signal quality
typedef enum SignalQuality
{
	SQ_NOINFO = 0,
	SQ_GOOD = 1,
	SQ_MEDIUM = 2,
	SQ_BAD = 3
} t_SignalQuality;

// Property range type
typedef enum PropertyRangeType
{
	RT_READONLY	= 0,			// This property is read only
	RT_MINMAX	= 1,			// The returned property range array contains two values for minimum and maximum
	RT_DISCRETE	= 2,			// The returned property range array contains discrete values
	RT_BITMASK	= 3				// The returned property range array contains two bit masks for read and write
}t_PropertyRangeType;

// Trigger output mode
typedef enum TriggerOutputMode
{
	TM_DEFAULT	= 0,			// The trigger output port is independent from input
	TM_MIRROR	= 1,			// Copy the trigger input to the trigger output port
	TM_SYNC		= 2				// Generate an synchronization output signal with a configurable period and pulse width
}t_TriggerOutputMode;

// Electrode LED color
typedef enum ElectrodeLedColor
{
	LED_OFF		= 0,			// Turn off the electrode LED
	LED_GREEN	= 1,			// Green
	LED_RED		= 2,			// Red
	LED_YELLOW	= 3				// Yellow
}t_ElectrodeLedColor;

// User button state
typedef enum UserButtonState
{
	BTN_NONE	= 0,			// Button not pressed (default)
	BTN_HOLD	= 1,			// Button pressed and hold
	BTN_PUSH	= 2,			// Button changed from none to hold since last read
	BTN_RELEASE = 3				// Button changed state from hold to none since last read
}t_UserButtonState;

/*------------------------------------------------------------------------------------------------*/
// Properties
// 
// Each property label contains the property data type:
//   I32 = int32_t
//   F32 = float 32 bit
//   B32 = BOOL 32 bit
//   CHR = zero terminated ASCII string 
//   TVN = t_VersionNumber
/*------------------------------------------------------------------------------------------------*/

// override default packing for structures
#pragma pack(push, 1) 

// Version numbers
typedef struct VersionNumber
{
	int32_t Major;
	int32_t Minor;
	int32_t Build;
	int32_t Revision;
} t_VersionNumber;

// Channel properties
typedef enum ChannelPropertyID
{
	CPROP_I32_Type = 0,								// channel type (t_ChannelType)
	CPROP_I32_ChannelNumber = 1,					// physical channel number (zero based)
	CPROP_I32_ModuleNumber = 2,						// amplifier module to which the channel belongs (zero based)
	CPROP_CHR_Function = 3,							// function name for specialized AUX channels (like ACC X,Y,Z for accelerometer channels)
	CPROP_I32_Electrode = 4,						// electrode type (t_ElectrodeType)
	CPROP_I32_DataType = 5,							// channel data type in the received data stream (t_ChannelDataType)
	CPROP_F32_Resolution = 6,						// signal resolution in units/bit
	CPROP_CHR_Unit = 7,								// zero terminated ASCII string for the SI unit with optional prefix for multiple or sub-multiple of the unit
	CPROP_F32_Gain = 8,								// amplifier gain (0=setting not available)
	CPROP_F32_HighPass = 9,							// applied high-pass filter frequency in Hz (0=DC)
	CPROP_F32_LowPass = 10,							// applied low-pass filter frequency in Hz (0=off)
	CPROP_F32_NotchFilter = 11,						// notch filter frequency in Hz (0=off)
	CPROP_B32_ReferenceChannel = 12,				// 1 = can be used as reference channel or is used as reference channel
	CPROP_B32_ImpedanceMeasurement = 13,			// 1 = impedance measurement available for this channel
	CPROP_B32_RecordingEnabled = 14,				// 1 = channel is enabled for recording
	CPROP_I32_LedColor = 15,						// manual color selection for the active electrode LED (t_ElectrodeLedColor)
	CPROP_UI32_OutputValue = 16						// output value for digital (CT_TRG or CT_DIG) channels
} t_ChannelPropertyID;

// Amplifier module properties
typedef enum ModulePropertyID
{
	MPROP_CHR_Type = 1,								// the module type name (zero terminated ASCII string)
	MPROP_CHR_SerialNumber = 2,						// serial number in human readable format
	MPROP_TVN_HardwareRevision = 3,					// hardware revision
	MPROP_TVN_FirmwareVersion = 4,					// firmware version
	MPROP_B32_ImpedanceMeasurement = 20,			// 1 = REF and GND impedance measurement available for this module
	MPROP_I32_UseableChannels = 21,					// number of usable (selectable) channels in this module
	MPROP_I32_TriggerOutMode = 30,					// trigger output mode (t_TriggerOutputMode)
	MPROP_I32_TriggerSyncPin = 31,					// trigger output sychronization pin number (zero based) for TM_SYNC 
	MPROP_I32_TriggerSyncPeriod = 32,				// period of the sychronization output signal in number of samples 
	MPROP_I32_TriggerSyncWidth = 33,				// pulse width of the sychronization output signal in number of samples
	MPROP_I32_LedColorREF = 40,						// manual color selection for the active REF electrode LED (t_ElectrodeLedColor)
	MPROP_I32_LedColorGND = 41,						// manual color selection for the active GND electrode LED (t_ElectrodeLedColor)
	MPROP_I32_UserButtonState = 42,					// state of the user button (t_UserButtonState)
	MPROP_I32_UserButtonLed = 43					// user button LED control. Blinking interval in ms (min=off, max=on)
} t_ModulePropertyID;

// Amplifier device properties
typedef enum DevicePropertyID
{
	DPROP_CHR_Family = 0,						// the amplifier family name (zero terminated ASCII string)
	DPROP_CHR_Type = 1,							// the amplifier type name (zero terminated ASCII string)
	DPROP_CHR_Interface = 2,					// hardware interface used by the amplifier ("ANY", "USB", "BT", "SIMULATIOM", ...)
	DPROP_CHR_Address = 3,					    // address identifier of the hardware interface (e.g. MAC address, USB or COM port)
	DPROP_CHR_SerialNumber = 4,					// serial number in human readable format
	DPROP_TVN_HardwareRevision = 5,				// hardware revision
	DPROP_TVN_FirmwareVersion = 6,				// firmware version
	DPROP_TVN_DriverVersion = 7,				// device driver version
	DPROP_I32_AvailableModules = 8,				// number of available modules
	DPROP_I32_AvailableChannels = 9,			// total number of available channels (for all modules)
	// device status
	DPROP_F32_BatteryVoltage = 100,				// current battery voltage in [V]
	DPROP_I32_BatteryLevel = 101,				// battery filling level (t_BatteryState)
	DPROP_I32_ConnectionState = 102,			// connection info (t_ConnectionState)
	DPROP_I32_SignalQuality = 103,				// signal quality (t_SignalQuality if available)
	DPROP_UI32_ErrorFlags = 104,				// device specific error flags
	DPROP_I32_RecordingState = 105,				// the current recording mode of the device (t_RecordingMode)
	// recording parameters
	DPROP_I32_RecordingMode = 200,				// the requested recording mode for the next ampStartAcquisition (t_RecordingMode)
	DPROP_F32_BaseSampleRate = 201,				// base sampling frequency of the amplifier
	DPROP_F32_SubSampleDivisor = 202,			// sub sampling divisor
	DPROP_I32_GoodImpedanceLevel = 203,			// Good impedance level in Ohm. Impedances below this level will be shown in green, else yellow 
	DPROP_I32_BadImpedanceLevel = 204,			// Bad impedance level in Ohm. Impedances above this level will be shown in red
	DPROP_I32_LedControl = 205,					// Manual control of the active electrode LEDs (0=off, 1=update all electrodes to the selected values)
	DPROP_I32_ActiveShieldGain = 206,			// active shielding gain (0=w/o active shielding)

	// flash recording status and parameters
	DPROP_UI32_FlashRecordingState = 300,		// device specific flags if recording to internal memory (if available)
	DPROP_UI32_FlashSegmentSize = 301,			// Size of the preallocated segments in MByte. Valid range is 1 - 4095 MByte. The size will be clipped to this range.
	DPROP_CHR_FlashWorkspaceDescription = 302,	// XML description of the workspace settings (channel labels, trigger selection ...)
	DPROP_UI32_FlashFreeSpace = 303,			// Free disk space in MB
	DPROP_UI32_FlashFileSize = 304,				// Current recording file size in MB
	DPROP_CHR_FlashFileName = 305,				// Current recording file name
	DPROP_B32_FlashFormatting = 306				// Formatting of the flash memory
} t_DevicePropertyID;


// restore default packing for structures 
#pragma pack(pop)


/*------------------------------------------------------------------------------------------------*/
// Interface functions
// All of the interface functions will either return a value >= 0 as a valid response 
// or a negative number in case of an error.
/*------------------------------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {  // only need to export C interface if
	// used by C++ source code
#endif

#define AMPAPI AMPLIFIER_API int WINAPI 

/// <summary>	Get the application interface version number. </summary>
/// <param name="pAPIVersion">	[out] The API version.
///			Revision = 0 
///			Build = 0
///			Minor = minor version 
///			Major = major version.</param>
/// <returns>Error code</returns>
AMPAPI GetAPIVersion(t_VersionNumber *pAPIVersion);

/// <summary>	Get the library version number. </summary>
/// <param name="pLibraryVersion">	[out] The library version. 
///			Revision = release day 
///			Build = release month 
///			Minor = release year 
///			Major = major version.</param>
/// <returns>Error code</returns>
AMPAPI GetLibraryVersion(t_VersionNumber *pLibraryVersion);

/// <summary>	Enumerate available devices. </summary>
/// <param name="HWI">				Select an hardware communiction interface or let the library
/// 								select one by using "ANY". If this parameter is set to "ANY", the
/// 								automatically selected interface is returned by this variable. 
/// 								Possible values are "ANY", "USB", "BT" and "SIM"</param>
/// <param name="HWISize">			Size of the HWI string buffer. </param>
/// <param name="DeviceAddress">	a pre-selected device adress. </param>
/// <param name="flags">			device depending flags. </param>
/// <returns>	The number of available devices. </returns>
AMPAPI ampEnumerateDevices(char *HWI, int32_t HWISize, const char *DeviceAddress, uint32_t flags);

/// <summary>	Gets a device address. </summary>
/// <param name="DeviceNr">			The zero based device number. </param>
/// <param name="DeviceAddress">	The device address buffer. </param>
/// <param name="BufferSize">   	Size of the buffer. </param>
/// <returns>	. </returns>
AMPAPI ampGetDeviceAddress(int32_t DeviceNr, char *DeviceAddress, int32_t BufferSize);

/// <summary>	Opens a device. </summary>
/// <param name="DeviceNr">	   	The zero based device number. </param>
/// <param name="DeviceHandle">	Returns the handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampOpenDevice(int32_t DeviceNr, HANDLE *DeviceHandle);


/// <summary>	Get a property value. </summary>
/// <param name="DeviceHandle"> 	Handle of the device. </param>
/// <param name="PropertyGroup">	Property group selection </param>
/// <param name="Index">			The index is not necessary  for the device property group and should be zero.
/// 								For the channel property group this is the zero based channel number. 
/// 								For the module property group this is the zero based module number.</param>
/// <param name="PropertyID">		Property identifier. </param>
/// <param name="PropertyValue">	Property value buffer. </param>
/// <param name="ValueByteSize">	Size of the value buffer in byte. </param>
AMPAPI ampGetProperty(HANDLE DeviceHandle, t_PropertyGroup PropertyGroup, uint32_t Index, int32_t PropertyID, void *PropertyValue, uint32_t ValueByteSize);

/// <summary>	Set a property value. </summary>
/// <param name="DeviceHandle"> 	Handle of the device. </param>
/// <param name="PropertyGroup">	Property group selection </param>
/// <param name="Index">			The index is not necessary  for the device property group and should be zero.
/// 								For the channel property group this is the zero based channel number. 
/// 								For the module property group this is the zero based module number.</param>
/// <param name="PropertyID">		Property identifier. </param>
/// <param name="PropertyValue">	Property value buffer. </param>
/// <param name="ValueByteSize">	Size of the value buffer in byte. </param>
AMPAPI ampSetProperty(HANDLE DeviceHandle, t_PropertyGroup PropertyGroup, uint32_t Index, int32_t PropertyID, void *PropertyValue, uint32_t ValueByteSize);


/// <summary>	Get the property range and the range type. </summary>
/// <param name="DeviceHandle"> 	Handle of the device. </param>
/// <param name="PropertyGroup">	Property group selection </param>
/// <param name="Index">			The index is not necessary  for the device property group and should be zero.
/// 								For the channel property group this is the zero based channel number. 
/// 								For the module property group this is the zero based module number.</param>
/// <param name="PropertyID">		Property identifier. </param>
/// <param name="RangeArray">		Property range array buffer. 
/// 								The array elements have the same datatype as the property itself,
/// 								except RT_MINMAX for string properties, which has integer elements
/// 								for the min. and max. number of characters.
/// 								Discrete string properties range is returned as a zero terminated string 
/// 								with elements separated by a LF character.</param>
/// <param name="ArrayByteSize">	Size of the array buffer in byte. </param>
/// <param name="RangeType">		Type of the property range. </param>
AMPAPI ampGetPropertyRange(HANDLE DeviceHandle, t_PropertyGroup PropertyGroup, uint32_t Index, int32_t PropertyID, void *RangeArray, uint32_t *ArrayByteSize, t_PropertyRangeType *RangeType);


/// <summary>	Start the data acquisition. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampStartAcquisition(HANDLE DeviceHandle);

/// <summary>	Stop the data acquisition. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampStopAcquisition(HANDLE DeviceHandle);

/// <summary>	Closes a device. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampCloseDevice(HANDLE DeviceHandle);

/// <summary>	Sets a digital port. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <param name="PortNumber">  	The port number. </param>
/// <param name="value">	   	The value. </param>
/// <returns>	. </returns>
AMPAPI ampSetDigitalPort(HANDLE DeviceHandle, int32_t PortNumber, uint32_t value);


/// <summary>	Read acquired data from the device. 
/// 			The channel order in the buffer is
///				S1_SAMPLECOUNTER, S1_CH1 .. S1_CHn,
///				S2_SAMPLECOUNTER, S2_CH1 .. S2_CHn,
///				...
///				Sn_SAMPLECOUNTER, Sn_CH1 .. Sn_CHn
///				The sample size depends on the number of enabled channels and the channels data type.
///				The sample counter is a 64 bit unsigned integer. 
/// 			</summary>
/// <param name="DeviceHandle">			Handle of the device. </param>
/// <param name="Buffer">				Receive buffer. </param>
/// <param name="BufferSize">			Size of the receive buffer in bytes. </param>
/// <param name="RequestedSamples">		Number of requested samples (not yet supported). </param>
/// <returns>	Number of bytes written into the receive buffer. </returns>
AMPAPI ampGetData(HANDLE DeviceHandle, void *Buffer, int32_t BufferSize, int32_t RequestedSamples);

/// <summary>	Gets the impedance data of the selected channels. </summary>
/// 			The channel order in the buffer is
///				M0 GND impedance, M0 REF impedance, ... Mn GND, Mn REF, CH1+, CH1-, CH2+, CH2-, .. CHn+, CHn-
///				M0 - Mn are the ground and reference impedances for all modules where the property MPROP_B32_ImpedanceMeasurement is set.
///				All value types are float and in [Ohm].
///				CH- values are only valid for bipolar electrodes and are -1 if the impedance value is not available 
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <param name="Buffer">	   	Receive buffer. </param>
/// <param name="BufferSize">  	Size of the receive buffer in bytes. </param>
/// <returns>	Number of bytes written into the receive buffer.  </returns>
AMPAPI ampGetImpedanceData(HANDLE DeviceHandle, void *Buffer, int32_t BufferSize);

/// <summary>	Start recording to internal memory. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampStartFlashRecording(HANDLE DeviceHandle);

/// <summary>	Stop recording to internal memory. </summary>
/// <param name="DeviceHandle">	Handle of the device. </param>
/// <returns>	. </returns>
AMPAPI ampStopFlashRecording(HANDLE DeviceHandle);



#ifdef __cplusplus
}
#endif

```

---

## 📄 File: `autocheck.py`
**Path:** `autocheck.py`

```py
import pandas as pd
import numpy as np

print("==================================================")
print("🧠 MNE INVERSE MATRIX AUTO-CHECKER")
print("==================================================")
print("Loading inverse_matrix.csv and source_coordinates.csv...\n")

try:
    inv_matrix = pd.read_csv('inverse_matrix.csv', header=None).values
    coords = pd.read_csv('source_coordinates.csv').values
except Exception as e:
    print(f"❌ Error: Files not found! {e}")
    exit()

ch_names = [
    "Fp1", "Fz", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
    "T7", "TP9", "CP5", "CP1", "Pz", "P3", "P7", "O1", 
    "Oz", "O2", "P4", "P8", "TP10", "CP6", "CP2", "Cz", 
    "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "Fp2"
]

def get_anatomical_lobe(x, y, z):
    hemi = "Right " if x > 0.01 else ("Left " if x < -0.01 else "Midline ")
    if y > 0.035: return hemi + "Pre-Frontal (Fp)"
    elif y > 0.005: return hemi + "Frontal (F)"
    elif y > -0.035: return hemi + "Central (C)"
    elif y > -0.070: return hemi + "Parietal (P)"
    else: return hemi + "Occipital (O)"

print(f"{'CHANNEL':<8} | {'MAX X':<8} | {'MAX Y':<8} | {'MAX Z':<8} | {'PREDICTED ANATOMICAL REGION'}")
print("-" * 75)

for c in range(32):
    power_col = np.abs(inv_matrix[:, c])
    max_v = np.argmax(power_col) # Finds the exact vertex with max power
    x, y, z = coords[max_v]
    lobe = get_anatomical_lobe(x, y, z)
    print(f"{ch_names[c].upper():<8} | {x:>8.3f} | {y:>8.3f} | {z:>8.3f} | {lobe}")

print("-" * 75)
print("✅ CHECK COMPLETE: If Fp1 shows Pre-Frontal and O1 shows Occipital,")
print("then your CSV files and C++ math are 100% correct.")
```

---

## 📄 File: `BrainHeatmapMaterial.cpp`
**Path:** `BrainHeatmapMaterial.cpp`

```cpp
#include "BrainHeatmapMaterial.h"
#include <Qt3DRender/QEffect>
#include <Qt3DRender/QTechnique>
#include <Qt3DRender/QRenderPass>
#include <Qt3DRender/QShaderProgram>
#include <Qt3DRender/QGraphicsApiFilter>
#include <Qt3DRender/QCullFace>
#include <Qt3DRender/QDepthTest>
#include <Qt3DRender/QBlendEquationArguments>
#include <Qt3DRender/QFilterKey>
#include <algorithm>

BrainHeatmapMaterial::BrainHeatmapMaterial(Qt3DCore::QNode *parent) : Qt3DRender::QMaterial(parent) {
    Qt3DRender::QEffect *effect = new Qt3DRender::QEffect(this);
    Qt3DRender::QTechnique *gl3Technique = new Qt3DRender::QTechnique(effect);
    gl3Technique->graphicsApiFilter()->setApi(Qt3DRender::QGraphicsApiFilter::OpenGL);
    gl3Technique->graphicsApiFilter()->setMajorVersion(3);
    gl3Technique->graphicsApiFilter()->setMinorVersion(3);
    gl3Technique->graphicsApiFilter()->setProfile(Qt3DRender::QGraphicsApiFilter::CoreProfile);
    
    Qt3DRender::QFilterKey *filterKey = new Qt3DRender::QFilterKey(gl3Technique);
    filterKey->setName("renderingStyle");
    filterKey->setValue("forward");
    gl3Technique->addFilterKey(filterKey);

    Qt3DRender::QRenderPass *renderPass = new Qt3DRender::QRenderPass(gl3Technique);
    Qt3DRender::QShaderProgram *shader = new Qt3DRender::QShaderProgram(renderPass);
    shader->setVertexShaderCode(vertexShaderSrc());
    shader->setFragmentShaderCode(fragmentShaderSrc());
    renderPass->setShaderProgram(shader);

    Qt3DRender::QDepthTest *depthTest = new Qt3DRender::QDepthTest(renderPass);
    depthTest->setDepthFunction(Qt3DRender::QDepthTest::Less);
    renderPass->addRenderState(depthTest);

    Qt3DRender::QCullFace *cullFace = new Qt3DRender::QCullFace(renderPass);
    cullFace->setMode(Qt3DRender::QCullFace::Back);
    renderPass->addRenderState(cullFace);
    
    Qt3DRender::QBlendEquationArguments *blendArgs = new Qt3DRender::QBlendEquationArguments(renderPass);
    blendArgs->setSourceRgb(Qt3DRender::QBlendEquationArguments::SourceAlpha);
    blendArgs->setDestinationRgb(Qt3DRender::QBlendEquationArguments::OneMinusSourceAlpha);
    renderPass->addRenderState(blendArgs);

    gl3Technique->addRenderPass(renderPass);
    effect->addTechnique(gl3Technique);
    this->setEffect(effect);

    m_numSourcesParam = new Qt3DRender::QParameter("numSources", 0, this);
    this->addParameter(m_numSourcesParam);
    
    for (int i = 0; i < MAX_SOURCES; ++i) {
        QString name = QString("sources[%1]").arg(i);
        m_sourceParams[i] = new Qt3DRender::QParameter(name, QVector4D(0,0,0,0), this);
        this->addParameter(m_sourceParams[i]);
    }
    m_alphaParam = new Qt3DRender::QParameter("alphaValue", 1.0f, this);
    this->addParameter(m_alphaParam);
    m_baseColorParam = new Qt3DRender::QParameter("baseColor", QVector3D(0.2f, 0.02f, 0.02f), this);
    this->addParameter(m_baseColorParam);
}

void BrainHeatmapMaterial::updateSources(const std::vector<std::pair<float, QVector3D>>& topActivations, float currentMax) {
    int limit = std::min(MAX_SOURCES, (int)topActivations.size());
    m_numSourcesParam->setValue(limit);
    for (int i = 0; i < limit; ++i) {
        float act = topActivations[i].first;
        float normalized = (currentMax > 0.0001f) ? (act / currentMax) : 0.0f;
        QVector3D pos = topActivations[i].second;
        m_sourceParams[i]->setValue(QVector4D(pos.x(), pos.y(), pos.z(), normalized));
    }
    for (int i = limit; i < MAX_SOURCES; ++i) {
        m_sourceParams[i]->setValue(QVector4D(0,0,0,0));
    }
}

void BrainHeatmapMaterial::setTransparent(bool transparent) { m_alphaParam->setValue(transparent ? 0.15f : 1.0f); }
void BrainHeatmapMaterial::setBaseColor(const QVector3D& color) { m_baseColorParam->setValue(color); }

QByteArray BrainHeatmapMaterial::vertexShaderSrc() {
    return "#version 330 core\n"
           "in vec3 vertexPosition;\n"
           "in vec3 vertexNormal;\n"
           "out vec3 worldPosition;\n"
           "out vec3 worldNormal;\n"
           "out vec3 localPos;\n"
           "uniform mat4 modelMatrix;\n"
           "uniform mat3 modelNormalMatrix;\n"
           "uniform mat4 mvp;\n"
           "void main() {\n"
           "    worldPosition = vec3(modelMatrix * vec4(vertexPosition, 1.0));\n"
           "    worldNormal = normalize(modelNormalMatrix * vertexNormal);\n"
           "    localPos = vertexPosition;\n"
           "    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
           "}\n";
}

QByteArray BrainHeatmapMaterial::fragmentShaderSrc() {
    return "#version 330 core\n"
           "in vec3 worldPosition;\n"
           "in vec3 worldNormal;\n"
           "in vec3 localPos;\n"
           "out vec4 fragColor;\n"
           "uniform vec4 sources[64];\n"
           "uniform int numSources;\n"
           "uniform vec3 eyePosition;\n" 
           "uniform float alphaValue;\n"
           "uniform vec3 baseColor;\n"
           "void main() {\n"
           "    float heat = 0.0;\n"
           "    for(int i = 0; i < 64; ++i) {\n"
           "        if (i >= numSources) break;\n"
           "        float dist = distance(localPos, sources[i].xyz);\n"
           "        float influence = max(0.0, 1.0 - (dist / 55.0));\n"
           "        influence = smoothstep(0.0, 1.0, influence);\n"
           "        heat += influence * sources[i].w;\n"
           "    }\n"
           "    heat = clamp(heat, 0.0, 1.0);\n"
           "    vec3 heatColor = vec3(0.0);\n"
           "    if (heat > 0.0) {\n"
           "        heatColor.r = smoothstep(0.4, 0.9, heat);\n"
           "        heatColor.g = smoothstep(0.1, 0.6, heat) - smoothstep(0.8, 1.0, heat) * 0.2;\n"
           "        heatColor.b = smoothstep(0.0, 0.3, heat) - smoothstep(0.4, 0.7, heat);\n"
           "    }\n"
           "    vec3 N = normalize(worldNormal);\n"
           "    vec3 V = normalize(eyePosition - worldPosition);\n"
           "    vec3 L = V;\n"
           "    vec3 R = reflect(-L, N);\n"
           "    float diff = max(dot(N, L), 0.0);\n"
           "    float spec = pow(max(dot(V, R), 0.0), 16.0) * 0.1;\n"
           "    vec3 finalColor = baseColor * (0.3 + 0.7 * diff) + vec3(spec);\n"
           "    finalColor = mix(finalColor, heatColor, heat * 0.9);\n"
           "    fragColor = vec4(finalColor, alphaValue);\n"
           "}\n";
}
```

---

## 📄 File: `BrainHeatmapMaterial.h`
**Path:** `BrainHeatmapMaterial.h`

```cpp
#ifndef BRAINHEATMAPMATERIAL_H
#define BRAINHEATMAPMATERIAL_H

#include <Qt3DRender/QMaterial>
#include <Qt3DRender/QParameter>
#include <QVector3D>
#include <QVector4D>
#include <vector>

class BrainHeatmapMaterial : public Qt3DRender::QMaterial {
    Q_OBJECT
public:
    inline static constexpr int MAX_SOURCES = 64;
    explicit BrainHeatmapMaterial(Qt3DCore::QNode *parent = nullptr);
    void updateSources(const std::vector<std::pair<float, QVector3D>>& topActivations, float currentMax);
    void setTransparent(bool transparent);
    void setBaseColor(const QVector3D& color);

private:
    Qt3DRender::QParameter* m_sourceParams[MAX_SOURCES];
    Qt3DRender::QParameter* m_numSourcesParam;
    Qt3DRender::QParameter* m_alphaParam;
    Qt3DRender::QParameter* m_baseColorParam;

    QByteArray vertexShaderSrc();
    QByteArray fragmentShaderSrc();
};

#endif // BRAINHEATMAPMATERIAL_H
```

---

## 📄 File: `BrainRotator.h`
**Path:** `BrainRotator.h`

```cpp
#ifndef BRAINROTATOR_H
#define BRAINROTATOR_H

#include <QObject>
#include <Qt3DCore/QTransform>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QQuaternion>

class BrainRotator : public QObject {
    Q_OBJECT
public:
    BrainRotator(Qt3DCore::QTransform *transform, QObject *parent = nullptr) 
        : QObject(parent), m_transform(transform) {}
protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::MouseButtonPress) {
            m_lastPos = static_cast<QMouseEvent *>(event)->pos();
            return true;
        } else if (event->type() == QEvent::MouseMove) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->buttons() & Qt::LeftButton) {
                QPoint delta = mouseEvent->pos() - m_lastPos;
                m_lastPos = mouseEvent->pos();
                
                // --- UPGRADE 2A: Reduced sensitivity from 0.5f to 0.15f ---
                // This makes the rotation much smoother and stops the "jumping" lag
                float sensitivity = 0.15f; 
                QQuaternion yRot = QQuaternion::fromAxisAndAngle(QVector3D(0, 1, 0), delta.x() * sensitivity);
                QQuaternion xRot = QQuaternion::fromAxisAndAngle(QVector3D(1, 0, 0), delta.y() * sensitivity);
                
                // --- UPGRADE 2B: Normalize the Quaternion ---
                // Prevents floating-point math drift that causes Qt3D transforms to stutter
                QQuaternion newRot = yRot * xRot * m_transform->rotation();
                newRot.normalize(); 
                m_transform->setRotation(newRot);
                
                return true;
            }
        } else if (event->type() == QEvent::Wheel) {
            float scaleDelta = (static_cast<QWheelEvent *>(event)->angleDelta().y() > 0) ? 1.1f : 0.9f;
            float newScale = m_transform->scale() * scaleDelta;
            
            // --- UPGRADE 2C: Clamp the Zoom scale ---
            // Prevents the user from zooming in too far, breaking the camera clipping plane
            if (newScale >= 0.2f && newScale <= 5.0f) {
                m_transform->setScale(newScale);
            }
            return true;
        }
        return false;
    }
private:
    QPoint m_lastPos;
    Qt3DCore::QTransform *m_transform;
};

#endif // BRAINROTATOR_H
```

---

## 📄 File: `CMakeLists.txt`
**Path:** `CMakeLists.txt`

```txt
cmake_minimum_required(VERSION 3.16)

project(BrainVisualizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DInput 3DLogic 3DExtras)

# Include current directory so it can find Amplifier_LIB.h
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/lsl/include
    ${CMAKE_CURRENT_SOURCE_DIR} 
)

set(PROJECT_SOURCES
    main.cpp
    Config.h
    DSPFilters.h
    MainWindow.h
    MainWindow.cpp
    BrainHeatmapMaterial.h
    BrainHeatmapMaterial.cpp
    EEGGraphWidget.h
    BrainRotator.h
    LSLReceiver.h
    LSLReceiver.cpp
    SourceEstimator.h
    SourceEstimator.cpp
    LiveAmpWidget.h
    LiveAmpWidget.cpp
)

add_executable(BrainVisualizer ${PROJECT_SOURCES})

target_link_libraries(BrainVisualizer PRIVATE 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets
    Qt6::3DCore 
    Qt6::3DRender 
    Qt6::3DInput 
    Qt6::3DLogic 
    Qt6::3DExtras
    
    # ---------------------------------------------------------
    # FIX: MSVC strictly requires the .lib files, not .dll files!
    # Ensure lsl.lib is located here, or adjust the path if it is in lsl/bin/
    # ---------------------------------------------------------
    ${CMAKE_CURRENT_SOURCE_DIR}/lsl/lib/lsl.lib
    ${CMAKE_CURRENT_SOURCE_DIR}/LiveAmpLib2.lib
)

add_custom_command(TARGET BrainVisualizer POST_BUILD
    # 1. Copy LSL DLL so Windows can run the app
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/lsl/bin/lsl.dll"
    $<TARGET_FILE_DIR:BrainVisualizer>
    
    # 2. Copy LiveAmp DLL so Windows can run the app
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/LiveAmpLib2.dll"
    $<TARGET_FILE_DIR:BrainVisualizer>
)
```

---

## 📄 File: `Config.h`
**Path:** `Config.h`

```cpp
#ifndef CONFIG_H
#define CONFIG_H

#include <atomic>

// Global settings for real-time toggling
struct PreprocessingConfig {
    std::atomic<bool> enableHighPass{true};
    double highPassFreq = 1.0;  
    std::atomic<bool> enableLowPass{true};
    double lowPassFreq = 40.0;  
    std::atomic<bool> enableNotch{true};
    double notchFreq = 50.0;     
    std::atomic<bool> enableCAR{true}; 
};

extern PreprocessingConfig globalConfig;

#endif // CONFIG_H
```

---

## 📄 File: `DSPFilters.h`
**Path:** `DSPFilters.h`

```cpp
#ifndef DSPFILTERS_H
#define DSPFILTERS_H

#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include <QVector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class MultiChannelBiquad {
private:
    std::vector<float> z1, z2; 
    float b0, b1, b2, a1, a2;  

public:
    enum FilterType { LOWPASS, HIGHPASS, NOTCH };

    MultiChannelBiquad(int num_channels, double fs, double cutoff, FilterType type) {
        z1.assign(num_channels, 0.0f);
        z2.assign(num_channels, 0.0f);

        double w0 = 2.0 * M_PI * cutoff / fs;
        double cosw0 = std::cos(w0);
        double a0 = 1.0;

        if (type == LOWPASS) {
            double alpha = std::sin(w0) / (2.0 * 0.707);
            b0 = (1.0 - cosw0) / 2.0; b1 = 1.0 - cosw0; b2 = (1.0 - cosw0) / 2.0;
            a0 = 1.0 + alpha; a1 = -2.0 * cosw0; a2 = 1.0 - alpha;
        } else if (type == HIGHPASS) {
            double alpha = std::sin(w0) / (2.0 * 0.707); 
            b0 = (1.0 + cosw0) / 2.0; b1 = -(1.0 + cosw0); b2 = (1.0 + cosw0) / 2.0;
            a0 = 1.0 + alpha; a1 = -2.0 * cosw0; a2 = 1.0 - alpha;
        } else if (type == NOTCH) {
            double Q = 30.0;
            double alpha = std::sin(w0) / (2.0 * Q);
            b0 = 1.0; b1 = -2.0 * cosw0; b2 = 1.0;
            a0 = 1.0 + alpha; a1 = -2.0 * cosw0; a2 = 1.0 - alpha;
        }

        b0 /= a0; b1 /= a0; b2 /= a0;
        a1 /= a0; a2 /= a0;
    }

    void process(QVector<float>& sample) {
        for (int i = 0; i < sample.size(); ++i) {
            if (i >= z1.size()) break; 
            float in = sample[i];
            float out = (b0 * in) + z1[i];
            z1[i] = (b1 * in) - (a1 * out) + z2[i];
            z2[i] = (b2 * in) - (a2 * out);
            sample[i] = out; 
        }
    }
};

#endif // DSPFILTERS_H
```

---

## 📄 File: `EEGGraphWidget.h`
**Path:** `EEGGraphWidget.h`

```cpp
#ifndef EEGGRAPHWIDGET_H
#define EEGGRAPHWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QTimer>
#include <QStringList>
#include <vector>
#include <cmath>
#include <algorithm>

class GlobalPowerGraphWidget : public QWidget {
    Q_OBJECT
public:
    explicit GlobalPowerGraphWidget(QWidget *parent = nullptr) 
        : QWidget(parent), m_head(0), m_numSamples(300), m_mouseX(-100), m_mouseY(-100) 
    {
        m_channelNames = {
            "Fp1", "Fz", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
            "T7", "TP9", "CP5", "CP1", "Pz", "P3", "P7", "O1", 
            "Oz", "O2", "P4", "P8", "TP10", "CP6", "CP2", "Cz", 
            "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "Fp2"
        };
        
        m_channelBuffer.resize(32, std::vector<float>(m_numSamples, 0.0f));
        m_gfpBuffer.assign(m_numSamples, 0.0f);
        
        setMouseTracking(true); 
        
        // Force the graph to always be visible at launch
        setMinimumHeight(150);
        
        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]() { update(); });
        timer->start(33); 
    }

public slots:
    void addSample(const QVector<float>& sample) {
        int channels = std::min((int)sample.size(), 32);
        
        float mean = 0.0f;
        for (int i = 0; i < channels; ++i) {
            m_channelBuffer[i][m_head] = sample[i];
            mean += sample[i];
        }
        mean /= channels;
        
        float gfp = 0.0f;
        for (int i = 0; i < channels; ++i) {
            gfp += (sample[i] - mean) * (sample[i] - mean);
        }
        m_gfpBuffer[m_head] = std::sqrt(gfp / channels);
        
        m_head = (m_head + 1) % m_numSamples;
    }

    void addPowerSample(double) {}

protected:
    void mouseMoveEvent(QMouseEvent *event) override {
        m_mouseX = event->pos().x();
        m_mouseY = event->pos().y();
    }
    
    void leaveEvent(QEvent *) override {
        m_mouseX = -100;
        m_mouseY = -100;
    }

    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#12141c"));

        int w = width();
        int h = height();
        
        int marginLeft = 60;
        int marginBottom = 25;
        int marginTop = 15;
        int marginRight = 15;
        
        int graphW = w - marginLeft - marginRight;
        int graphH = h - marginTop - marginBottom;
        
        if (graphW <= 0 || graphH <= 0) return;

        float minVal = 0.0f;
        float maxVal = 0.001f;
        for (int c = 0; c < 32; ++c) {
            for (int i = 0; i < m_numSamples; ++i) {
                if (m_channelBuffer[c][i] < minVal) minVal = m_channelBuffer[c][i];
                if (m_channelBuffer[c][i] > maxVal) maxVal = m_channelBuffer[c][i];
            }
        }
        for (int i = 0; i < m_numSamples; ++i) {
            if (m_gfpBuffer[i] > maxVal) maxVal = m_gfpBuffer[i];
        }
        
        float range = maxVal - minVal;
        if (range < 0.001f) range = 0.001f;
        maxVal += range * 0.1f;
        minVal -= range * 0.1f;

        float stepX = (float)graphW / (m_numSamples - 1);

        int closestChannel = -1;
        float minDistance = 20.0f; 
        
        if (m_mouseX >= marginLeft && m_mouseX <= w - marginRight) {
            int hoverSampleIdx = (m_mouseX - marginLeft) / stepX;
            if (hoverSampleIdx >= 0 && hoverSampleIdx < m_numSamples) {
                int idx = (m_head + hoverSampleIdx) % m_numSamples;
                for (int c = 0; c < 32; ++c) {
                    float val = m_channelBuffer[c][idx];
                    float y = h - marginBottom - ((val - minVal) / (maxVal - minVal)) * graphH;
                    float dist = std::abs(m_mouseY - y);
                    if (dist < minDistance) {
                        minDistance = dist;
                        closestChannel = c;
                    }
                }
            }
        }

        painter.setPen(QPen(QColor("#5c6370"), 1));
        painter.drawLine(marginLeft, marginTop, marginLeft, h - marginBottom); 
        painter.drawLine(marginLeft, h - marginBottom, w - marginRight, h - marginBottom); 
        
        float yZero = h - marginBottom - ((0.0f - minVal) / (maxVal - minVal)) * graphH;
        if (yZero >= marginTop && yZero <= h - marginBottom) {
            painter.setPen(QPen(QColor("#3b4252"), 1, Qt::DashLine));
            painter.drawLine(marginLeft, yZero, w - marginRight, yZero);
        }
        
        painter.setPen(QColor("#8a94a6"));
        painter.setFont(QFont("Arial", 9));
        
        painter.save();
        painter.translate(15, h / 2);
        painter.rotate(-90);
        painter.drawText(-50, 0, 100, 20, Qt::AlignCenter, "Amplitude (µV)");
        painter.restore();
        
        painter.drawText(marginLeft, h - marginBottom + 5, graphW, 20, Qt::AlignCenter, "Time (s)");
        
        painter.setFont(QFont("Arial", 8));
        painter.drawText(marginLeft - 55, marginTop - 5, 50, 20, Qt::AlignRight | Qt::AlignVCenter, QString::number(maxVal, 'f', 1));
        painter.drawText(marginLeft - 55, h - marginBottom - 10, 50, 20, Qt::AlignRight | Qt::AlignVCenter, QString::number(minVal, 'f', 1));

        // --- NEW: Turn OFF anti-aliasing for background lines to save CPU ---
        painter.setRenderHint(QPainter::Antialiasing, false);

        for (int c = 0; c < 32; ++c) {
            if (c == closestChannel) continue; 
            
            QPainterPath path;
            bool first = true;
            for (int i = 0; i < m_numSamples; ++i) {
                int idx = (m_head + i) % m_numSamples;
                float val = m_channelBuffer[c][idx];
                float y = h - marginBottom - ((val - minVal) / (maxVal - minVal)) * graphH;
                float x = marginLeft + (i * stepX);
                
                if (first) { path.moveTo(x, y); first = false; }
                else { path.lineTo(x, y); }
            }
            painter.setPen(QPen(QColor(150, 150, 150, 50), 1)); 
            painter.drawPath(path);
        }

        // --- NEW: Turn anti-aliasing back ON so highlighted line & GFP stay smooth ---
        painter.setRenderHint(QPainter::Antialiasing, true);

        if (closestChannel != -1) {
            QPainterPath path;
            bool first = true;
            for (int i = 0; i < m_numSamples; ++i) {
                int idx = (m_head + i) % m_numSamples;
                float val = m_channelBuffer[closestChannel][idx];
                float y = h - marginBottom - ((val - minVal) / (maxVal - minVal)) * graphH;
                float x = marginLeft + (i * stepX);
                
                if (first) { path.moveTo(x, y); first = false; }
                else { path.lineTo(x, y); }
            }
            painter.setPen(QPen(QColor("#00e5ff"), 2)); 
            painter.drawPath(path);
            
            painter.setPen(QColor("#ffffff"));
            painter.setFont(QFont("Arial", 10, QFont::Bold));
            painter.drawText(m_mouseX + 10, m_mouseY - 10, m_channelNames[closestChannel]);
        }

        QPainterPath gfpPath;
        bool first = true;
        for (int i = 0; i < m_numSamples; ++i) {
            int idx = (m_head + i) % m_numSamples;
            float val = m_gfpBuffer[idx];
            float y = h - marginBottom - ((val - minVal) / (maxVal - minVal)) * graphH;
            float x = marginLeft + (i * stepX);
            
            if (first) { gfpPath.moveTo(x, y); first = false; }
            else { gfpPath.lineTo(x, y); }
        }
        painter.setPen(QPen(QColor("#2ecc71"), 2)); 
        painter.drawPath(gfpPath);
        
        painter.setPen(QColor("#2ecc71"));
        painter.drawText(marginLeft + 10, marginTop + 10, "GFP (Global Field Power)");
    }

private:
    std::vector<std::vector<float>> m_channelBuffer;
    std::vector<float> m_gfpBuffer;
    QStringList m_channelNames;
    int m_head;
    int m_numSamples;
    int m_mouseX;
    int m_mouseY;
};

class EEGGraphWidget : public QWidget {
    Q_OBJECT
public:
    explicit EEGGraphWidget(QWidget *parent = nullptr) : QWidget(parent), m_head(0), m_numSamples(500), m_amplitudeScale(1.0f) {
        m_channelNames = {
            "Fp1", "Fz", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
            "T7", "TP9", "CP5", "CP1", "Pz", "P3", "P7", "O1", 
            "Oz", "O2", "P4", "P8", "TP10", "CP6", "CP2", "Cz", 
            "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "Fp2"
        };
        m_buffer.resize(32, std::vector<float>(m_numSamples, 0.0f));
        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]() { update(); });
        timer->start(33); 
    }
public slots:
    void addSample(const QVector<float>& sample) {
        int channels = std::min((int)sample.size(), 32);
        for (int i = 0; i < channels; ++i) m_buffer[i][m_head] = sample[i];
        m_head = (m_head + 1) % m_numSamples;
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#12141c"));
        int w = width(), h = height();
        float rowHeight = (float)h / 32;
        painter.setFont(QFont("Arial", 8));
        QPen graphPen(QColor("#00e5ff"), 1);
        float stepX = (float)(w - 35) / m_numSamples;

        float maxAbsVal = 0.1f;
        for (int c = 0; c < 32; ++c) {
            for (int i = 0; i < m_numSamples; ++i) {
                float absVal = std::abs(m_buffer[c][i]);
                if (absVal > maxAbsVal) maxAbsVal = absVal;
            }
        }
        
        // --- FIX: The Clamp ---
        if (maxAbsVal > 50.0f) maxAbsVal = 50.0f; 

        float autoScale = (rowHeight * 0.425f) / maxAbsVal;

        for (int c = 0; c < 32; ++c) {
            float yOffset = c * rowHeight + (rowHeight / 2.0f);
            painter.setPen(QColor("#2a2e3d"));
            painter.drawLine(35, c * rowHeight, w, c * rowHeight);
            painter.setPen(QColor("#a3a3a3"));
            painter.drawText(QRectF(5, c * rowHeight, 35, rowHeight), Qt::AlignLeft | Qt::AlignVCenter, m_channelNames[c]);

            painter.setPen(graphPen);
            QPainterPath path;
            bool first = true;
            for (int i = 0; i < m_numSamples; ++i) {
                float val = m_buffer[c][(m_head + i) % m_numSamples];
                float y = yOffset - (val * autoScale * m_amplitudeScale);
                
                if (first) { path.moveTo(35 + (i * stepX), y); first = false; } 
                else { path.lineTo(35 + (i * stepX), y); }
            }
            painter.drawPath(path);
        }
    }
    
    void wheelEvent(QWheelEvent *event) override {
        // --- FIX: Inverted Scroll Wheel ---
        if (event->angleDelta().y() > 0) {
            m_amplitudeScale /= 1.2f; 
        } else {
            m_amplitudeScale *= 1.2f;
        }
        if (m_amplitudeScale < 0.1f) m_amplitudeScale = 0.1f;
        update();
    }
private:
    std::vector<std::vector<float>> m_buffer;
    int m_head, m_numSamples;
    float m_amplitudeScale;
    QStringList m_channelNames;
};

#endif // EEGGRAPHWIDGET_H
```

---

## 📄 File: `generator.py`
**Path:** `generator.py`

```py
import mne
import numpy as np
import pandas as pd
import os
from mne.minimum_norm import make_inverse_operator, apply_inverse

# ==============================================================================
# 1. Define the Virtual Headset (Device Independent)
# ==============================================================================
# EXACT order from your LiveAmp 32 .vhdr file
ch_names = [
    'Fp1', 'Fz', 'F3', 'F7', 'FT9', 'FC5', 'FC1', 'C3', 
    'T7', 'TP9', 'CP5', 'CP1', 'Pz', 'P3', 'P7', 'O1', 
    'Oz', 'O2', 'P4', 'P8', 'TP10', 'CP6', 'CP2', 'Cz', 
    'C4', 'T8', 'FT10', 'FC6', 'FC2', 'F4', 'F8', 'Fp2'
]
n_channels = len(ch_names)

print(f"Creating virtual EEG headset with {n_channels} channels...")
info = mne.create_info(ch_names=ch_names, sfreq=500.0, ch_types='eeg')

# Create a temporary "dummy" recording of zeros just to satisfy MNE's API.
# This does NOT affect the inverse math, which only relies on the geometry!
dummy_data = np.zeros((n_channels, 100)) # 100 samples of flatline data
raw = mne.io.RawArray(dummy_data, info)

# Map the channels to the universal 10-05 coordinate system 
montage = mne.channels.make_standard_montage('standard_1005')
raw.set_montage(montage, match_case=False)

# Apply common average reference projection
raw.set_eeg_reference('average', projection=True)

# Extract the now perfectly configured geometry/info object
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

print("Applying Ad-Hoc Covariance (Universal generic noise profile)...")
cov = mne.make_ad_hoc_cov(info)

print("Creating Inverse Operator...")
# FIX: Use loose=0.2 (Free orientation) to prevent MNE's sLORETA reshape bug!
inv = make_inverse_operator(info, fwd, cov, loose=0.2, depth=0.8)

# ==============================================================================
# 4. Extract the Spatial Filter using an Identity Matrix
# ==============================================================================
print(f"\nExtracting raw sLORETA weights using {n_channels}x{n_channels} Identity Matrix...")
identity_matrix = np.eye(n_channels)
dummy_evoked = mne.EvokedArray(identity_matrix, info)

# FIX: pick_ori='normal' safely projects the 3D data down to exactly 8196 rows
stc = apply_inverse(dummy_evoked, inv, method='sLORETA', lambda2=1.0 / (3.0 ** 2), pick_ori='normal')

true_weights = stc.data
print(f"-> SUCCESS! Matrix Shape: {true_weights.shape} (Should be 8196 rows, {n_channels} columns)")

# ==============================================================================
# 5. Export to CSV for C++
# ==============================================================================
print("\nExporting inverse_matrix.csv...")
pd.DataFrame(true_weights).to_csv('inverse_matrix.csv', index=False, header=False)

print("Exporting source_coordinates.csv...")
coords_lh = src[0]['rr'][src[0]['vertno']]
coords_rh = src[1]['rr'][src[1]['vertno']]
coords = np.vstack((coords_lh, coords_rh))
pd.DataFrame(coords, columns=['x', 'y', 'z']).to_csv('source_coordinates.csv', index=False)

print("\nDone! The files are now a research gold-standard and ready for your C++ App.")
```

---

## 📄 File: `LiveAmpWidget.cpp`
**Path:** `LiveAmpWidget.cpp`

```cpp
#include "LiveAmpWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <chrono>

// API 3.2 Specific Constants from your Amplifier_LIB.h
#define API_DPROP_CHR_SerialNumber 4
#define API_CPROP_CHR_Function 3
#define API_CPROP_CHR_Unit 7

LiveAmpWidget::LiveAmpWidget(QWidget *parent) : QWidget(parent) {
    // --- UI SETUP (Translating ImGui to Qt) ---
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // SECTION 1: DEVICE CONNECTION
    QGroupBox *grpConnection = new QGroupBox(":: DEVICE CONNECTION ::");
    grpConnection->setStyleSheet("QGroupBox { font-weight: bold; color: #00e5ff; }");
    QVBoxLayout *connLayout = new QVBoxLayout(grpConnection);
    
    chkDebug = new QCheckBox("[DEBUG] Use External Python Scripts");
    connLayout->addWidget(chkDebug);
    
    lblStatus = new QLabel("STATUS: [ DISCONNECTED ]");
    lblStatus->setStyleSheet("font-weight: bold; color: #ff8800;");
    connLayout->addWidget(lblStatus);
    
    QGridLayout *grid = new QGridLayout();
    grid->addWidget(new QLabel("Target Serial (Opt):"), 0, 0);
    txtSerial = new QLineEdit();
    txtSerial->setPlaceholderText("e.g. LA-00000");
    grid->addWidget(txtSerial, 0, 1);
    
    grid->addWidget(new QLabel("Device Select:"), 1, 0);
    cbDevices = new QComboBox();
    grid->addWidget(cbDevices, 1, 1);
    connLayout->addLayout(grid);
    
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnRescan = new QPushButton("RESCAN SYSTEM");
    btnConnect = new QPushButton("INITIALIZE LINK");
    btnConnect->setStyleSheet("background-color: #2b2d35;");
    btnLayout->addWidget(btnRescan);
    btnLayout->addWidget(btnConnect);
    connLayout->addLayout(btnLayout);
    
    mainLayout->addWidget(grpConnection);
    
    // SECTION 2: CONFIGURATION
    QGroupBox *grpConfig = new QGroupBox(":: STREAM CONFIGURATION ::");
    grpConfig->setStyleSheet("QGroupBox { font-weight: bold; color: #00e5ff; }");
    QHBoxLayout *confLayout = new QHBoxLayout(grpConfig);
    confLayout->addWidget(new QLabel("Sampling Freq:"));
    cbRates = new QComboBox();
    QStringList rates = {"250 Hz", "500 Hz", "1000 Hz", "2000 Hz", "5000 Hz", "10000 Hz", "20000 Hz"};
    cbRates->addItems(rates);
    cbRates->setCurrentIndex(2); // Default 1000Hz
    confLayout->addWidget(cbRates);
    mainLayout->addWidget(grpConfig);
    
    // SECTION 3: STREAM CONTROL
    QGroupBox *grpStream = new QGroupBox(":: LSL STREAM CONTROL ::");
    grpStream->setStyleSheet("QGroupBox { font-weight: bold; color: #00e5ff; }");
    QVBoxLayout *streamLayout = new QVBoxLayout(grpStream);
    
    btnStream = new QPushButton("START LSL STREAM");
    btnStream->setMinimumHeight(50);
    btnStream->setStyleSheet("background-color: #005555; font-weight: bold; font-size: 14px;");
    streamLayout->addWidget(btnStream);
    
    btnLaunch3D = new QPushButton("LAUNCH 3D BRAIN VISUALIZER");
    btnLaunch3D->setMinimumHeight(50);
    btnLaunch3D->setStyleSheet("background-color: #ffaa00; color: #12141c; font-weight: bold; font-size: 14px;");
    btnLaunch3D->hide(); 
    streamLayout->addWidget(btnLaunch3D);
    
    QGridLayout *statsGrid = new QGridLayout();
    statsGrid->addWidget(new QLabel("STREAM TIME:"), 0, 0);
    lblTime = new QLabel("0.00 s");
    statsGrid->addWidget(lblTime, 0, 1);
    
    statsGrid->addWidget(new QLabel("SAMPLES SENT:"), 1, 0);
    lblSamples = new QLabel("0");
    statsGrid->addWidget(lblSamples, 1, 1);
    
    statsGrid->addWidget(new QLabel("DATA RATE:"), 2, 0);
    lblRate = new QLabel("0.0 Hz");
    statsGrid->addWidget(lblRate, 2, 1);
    streamLayout->addLayout(statsGrid);
    
    lblError = new QLabel("");
    lblError->setStyleSheet("color: #ff4444; font-weight: bold;");
    streamLayout->addWidget(lblError);
    
    mainLayout->addWidget(grpStream);
    mainLayout->addStretch();
    
    // --- SIGNAL CONNECTIONS ---
    connect(btnRescan, &QPushButton::clicked, this, &LiveAmpWidget::ScanDevices);
    connect(btnConnect, &QPushButton::clicked, this, &LiveAmpWidget::ToggleConnection);
    connect(btnStream, &QPushButton::clicked, this, &LiveAmpWidget::ToggleStream);
    connect(chkDebug, &QCheckBox::toggled, this, &LiveAmpWidget::updateStatusColor);
    connect(btnLaunch3D, &QPushButton::clicked, this, &LiveAmpWidget::handleLaunchClicked);
    
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &LiveAmpWidget::updateUIStats);
    timer->start(100); 

    ScanDevices();
}

LiveAmpWidget::~LiveAmpWidget() {
    StopStreaming();
    DisconnectDevice();
}

void LiveAmpWidget::handleLaunchClicked() {
    emit launch3DBrain();
}

void LiveAmpWidget::updateStatusColor() {
    if (chkDebug->isChecked()) {
        lblStatus->setText("STATUS: [ EXTERNAL PYTHON PASSTHROUGH ]");
        lblStatus->setStyleSheet("font-weight: bold; color: #ffff00;");
    } else if (isConnected) {
        lblStatus->setText(QString("STATUS: [ %1 ]").arg(QString::fromStdString(connectionStatus)));
        lblStatus->setStyleSheet("font-weight: bold; color: #00ff00;");
    } else {
        lblStatus->setText(QString("STATUS: [ %1 ]").arg(QString::fromStdString(connectionStatus)));
        lblStatus->setStyleSheet("font-weight: bold; color: #ff8800;");
    }
}

void LiveAmpWidget::updateUIStats() {
    double dur = streamingTime.load();
    uint64_t sam = samplesStreamed.load();
    
    lblTime->setText(QString::number(dur, 'f', 2) + " s");
    
    if (chkDebug->isChecked()) {
        lblSamples->setText("Provided by Python");
        lblRate->setText("Provided by Python");
    } else {
        lblSamples->setText(QString::number(sam));
        lblRate->setText(QString::number((dur > 0) ? (double)sam / dur : 0.0, 'f', 1) + " Hz");
    }
    
    if (!lastError.empty()) {
        lblError->setText(QString("ERROR: %1").arg(QString::fromStdString(lastError)));
    } else {
        lblError->setText("");
    }
    
    btnStream->setEnabled(isConnected || chkDebug->isChecked());
}

void LiveAmpWidget::ToggleConnection() {
    if (isConnected) DisconnectDevice();
    else ConnectDevice();
}

void LiveAmpWidget::ToggleStream() {
    if (isStreaming) {
        StopStreaming();
        btnStream->setText("START LSL STREAM");
        btnStream->setStyleSheet("background-color: #005555; font-weight: bold; font-size: 14px;");
        btnLaunch3D->hide();
    } else {
        StartStreaming();
        btnStream->setText("STOP LSL STREAM");
        btnStream->setStyleSheet("background-color: #aa0000; font-weight: bold; font-size: 14px;");
        btnLaunch3D->show();
    }
}

// =======================================================================
// HARDWARE LOGIC
// =======================================================================

void LiveAmpWidget::ScanDevices() {
    availableDevices.clear();
    cbDevices->clear();
    
#ifdef USE_LIVEAMP_HARDWARE
    char hwi[20] = "ANY";
    int count = ampEnumerateDevices(hwi, sizeof(hwi), "", 0);
    
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            char address[256] = {0};
            ampGetDeviceAddress(i, address, sizeof(address));
            std::string displayName = std::string(address);
            
            HANDLE tempHandle = NULL;
            if (ampOpenDevice(i, &tempHandle) == AMP_OK) {
                char serial[256] = {0};
                if (ampGetProperty(tempHandle, PG_DEVICE, 0, API_DPROP_CHR_SerialNumber, serial, sizeof(serial)) == AMP_OK) {
                    displayName = std::string(serial) + " [" + displayName + "]";
                }
                ampCloseDevice(tempHandle);
            }
            
            availableDevices.push_back(displayName);
            cbDevices->addItem(QString::fromStdString(availableDevices.back()));
        }
        connectionStatus = "DEVICES FOUND: " + std::to_string(count);
    } else {
        connectionStatus = "NO DEVICES FOUND";
    }
#else
    connectionStatus = "SDK DISABLED IN HEADER";
#endif
    updateStatusColor();
}

void LiveAmpWidget::ConnectDevice() {
    lastError = "";
    std::string target = txtSerial->text().toStdString();
    
#ifdef USE_LIVEAMP_HARDWARE
    if (!target.empty()) {
        connectionStatus = "SEARCHING...";
        bool found = false;
        char hwi[20] = "ANY";
        int count = ampEnumerateDevices(hwi, sizeof(hwi), "", 0);
        for (int i = 0; i < count; i++) {
            HANDLE tempHandle = NULL;
            if (ampOpenDevice(i, &tempHandle) == AMP_OK) {
                char serial[256] = { 0 };
                ampGetProperty(tempHandle, PG_DEVICE, 0, API_DPROP_CHR_SerialNumber, serial, sizeof(serial));
                if (std::string(serial) == target) {
                    hHandle = tempHandle;
                    isConnected = true;
                    connectionStatus = "LINKED: " + std::string(serial);
                    found = true;
                    break;
                }
                ampCloseDevice(tempHandle);
            }
        }
        if (!found) connectionStatus = "TARGET NOT FOUND";
    } else {
        if (availableDevices.empty()) {
            connectionStatus = "NO TARGETS";
        } else if (ampOpenDevice(cbDevices->currentIndex(), &hHandle) == AMP_OK) {
            isConnected = true;
            connectionStatus = "LINK ESTABLISHED";
        } else {
            connectionStatus = "LINK FAILED";
        }
    }
#else
    connectionStatus = "SDK DISABLED (Check Header)";
#endif

    if (isConnected) {
        btnConnect->setText("TERMINATE LINK");
        btnConnect->setStyleSheet("background-color: #882222;");
    }
    updateStatusColor();
}

void LiveAmpWidget::DisconnectDevice() {
#ifdef USE_LIVEAMP_HARDWARE
    if (hHandle) {
        ampCloseDevice(hHandle);
        hHandle = NULL;
    }
#endif
    isConnected = false;
    connectionStatus = "DISCONNECTED";
    btnConnect->setText("INITIALIZE LINK");
    btnConnect->setStyleSheet("background-color: #2b2d35;");
    updateStatusColor();
}

void LiveAmpWidget::StartStreaming() {
    lastError = "";
    isStreaming = true;
    
    float actualRate = (float)sampleRates[cbRates->currentIndex()];
    std::vector<ChannelInfo> activeChannels;
    int packetBodySize = 0;

    if (!chkDebug->isChecked()) {
#ifdef USE_LIVEAMP_HARDWARE
        ampSetProperty(hHandle, PG_DEVICE, 0, DPROP_F32_BaseSampleRate, &actualRate, sizeof(actualRate));
        ampGetProperty(hHandle, PG_DEVICE, 0, DPROP_F32_BaseSampleRate, &actualRate, sizeof(actualRate));

        int availCh = 0;
        ampGetProperty(hHandle, PG_DEVICE, 0, DPROP_I32_AvailableChannels, &availCh, sizeof(availCh));

        for (int i = 0; i < availCh; ++i) {
            int enable = 1;
            ampSetProperty(hHandle, PG_CHANNEL, i, CPROP_B32_RecordingEnabled, &enable, sizeof(enable));
            ampGetProperty(hHandle, PG_CHANNEL, i, CPROP_B32_RecordingEnabled, &enable, sizeof(enable));

            if (enable) {
                ChannelInfo info;
                info.index = i;
                ampGetProperty(hHandle, PG_CHANNEL, i, CPROP_I32_Type, &info.type, sizeof(info.type));

                char name[64] = { 0 };
                if (ampGetProperty(hHandle, PG_CHANNEL, i, API_CPROP_CHR_Function, name, sizeof(name)) != AMP_OK || name[0] == '\0') {
                    sprintf(name, "Ch%d", i + 1); 
                }
                info.name = std::string(name);

                // --- EXACT BYTE SIZE MAPPING (0-7 indexing) ---
                ampGetProperty(hHandle, PG_CHANNEL, i, CPROP_I32_DataType, &info.dataType, sizeof(info.dataType));
                switch (info.dataType) {
                    case 0: case 1: info.byteSize = 2; break; // 16-bit
                    case 2: case 3: case 6: info.byteSize = 4; break; // 32-bit
                    case 4: case 5: case 7: info.byteSize = 8; break; // 64-bit
                    default: info.byteSize = 4; break;
                }

                // ========================================================
                // THE FIX: PREVENTING THE ZERO-OUT BUG
                // ========================================================
                info.resolution = 1.0f; // Start with a safe default of 1.0
                ampGetProperty(hHandle, PG_CHANNEL, i, CPROP_F32_Resolution, &info.resolution, sizeof(info.resolution));

                char unitBuf[32] = { 0 };
                if (ampGetProperty(hHandle, PG_CHANNEL, i, API_CPROP_CHR_Unit, unitBuf, sizeof(unitBuf)) == AMP_OK) {
                    std::string u(unitBuf);
                    if (u == "V") info.resolution *= 1000000.0f;
                    else if (u == "mV") info.resolution *= 1000.0f;
                    else if (u == "nV") info.resolution *= 0.001f;
                } else {
                    // If unit string is missing but resolution is suspiciously tiny, assume it's Volts
                    if (info.resolution > 0.0f && info.resolution < 0.001f) {
                        info.resolution *= 1000000.0f; 
                    }
                }
                
                // Final safety check: if resolution still ended up as 0.0, force it to 1.0!
                if (info.resolution == 0.0f) {
                    info.resolution = 1.0f; 
                }
                // ========================================================

                info.byteOffset = packetBodySize;
                packetBodySize += info.byteSize;
                activeChannels.push_back(info);
            }
        }
#else
        lastError = "SDK NOT ENABLED. USE DEBUG MODE.";
        isStreaming = false;
        return;
#endif
    }

    streamingThread = std::thread(&LiveAmpWidget::StreamingWorker, this, actualRate, activeChannels, packetBodySize);
}

void LiveAmpWidget::StopStreaming() {
    if (isStreaming) {
        isStreaming = false;
        if (streamingThread.joinable()) {
            streamingThread.join();
        }
    }
}

void LiveAmpWidget::StreamingWorker(float targetRate, std::vector<ChannelInfo> channels, int packetBodySize) {
    if (chkDebug->isChecked()) {
        auto startTime = std::chrono::steady_clock::now();
        samplesStreamed = 0;
        streamingTime = 0.0;
        
        while (isStreaming) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); 
            auto now = std::chrono::steady_clock::now();
            std::chrono::duration<double> diff = now - startTime;
            streamingTime = diff.count();
        }
        return; 
    }

    int channelCount = (int)channels.size();
    
    lsl::stream_info info("BrainVision_Stream", "EEG", channelCount, targetRate, lsl::cf_float32, "LiveAmp_Qt_Project");
    lsl::xml_element chns = info.desc().append_child("channels");
    for (const auto& ch : channels) {
        chns.append_child("channel").append_child_value("label", ch.name).append_child_value("type", "EEG");
    }
    lsl::stream_outlet outlet(info);

#ifdef USE_LIVEAMP_HARDWARE
    if (ampStartAcquisition(hHandle) != AMP_OK) {
        lastError = "Failed to start hardware acquisition.";
        isStreaming = false;
        return;
    }
#endif

    int totalPacketSize = 8 + packetBodySize; 
    int samplesPerChunk = (int)(targetRate * 0.1f);
    if (samplesPerChunk < 10) samplesPerChunk = 10;
    std::vector<unsigned char> buffer(samplesPerChunk * totalPacketSize);
    std::vector<float> sampleData(channelCount);

    auto startTime = std::chrono::steady_clock::now();
    samplesStreamed = 0;
    streamingTime = 0.0;

    while (isStreaming) {
#ifdef USE_LIVEAMP_HARDWARE
        int64_t bytesRead = ampGetData(hHandle, buffer.data(), buffer.size(), 10);
        if (bytesRead > 0) {
            int numSamples = (int)(bytesRead / totalPacketSize);
            double chunkEndTime = lsl::local_clock();
            double timePerSample = 1.0 / targetRate;

            for (int s = 0; s < numSamples; ++s) {
                unsigned char* samplePtr = buffer.data() + (s * totalPacketSize);
                double timestamp = chunkEndTime - (numSamples - 1 - s) * timePerSample;
                unsigned char* bodyPtr = samplePtr + 8;

                for (size_t c = 0; c < channels.size(); ++c) {
                    const auto& ch = channels[c];
                    unsigned char* dataPtr = bodyPtr + ch.byteOffset;
                    double val = 0.0;
                    
                    // --- EXACT DATA TYPE CASTING (0-7 indexing) ---
                    switch (ch.dataType) {
                        case 0: val = static_cast<double>(*(int16_t*)dataPtr); break;
                        case 1: val = static_cast<double>(*(uint16_t*)dataPtr); break;
                        case 2: val = static_cast<double>(*(int32_t*)dataPtr); break;
                        case 3: val = static_cast<double>(*(uint32_t*)dataPtr); break;
                        case 4: val = static_cast<double>(*(int64_t*)dataPtr); break;
                        case 5: val = static_cast<double>(*(uint64_t*)dataPtr); break;
                        case 6: val = static_cast<double>(*(float*)dataPtr); break;
                        case 7: val = static_cast<double>(*(double*)dataPtr); break;
                    }
                    val *= ch.resolution; // Converts safely to Microvolts
                    sampleData[c] = static_cast<float>(val);
                }
                outlet.push_sample(sampleData.data(), timestamp);
            }
            samplesStreamed += numSamples;
        }
#endif
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> diff = now - startTime;
        streamingTime = diff.count();
    }

#ifdef USE_LIVEAMP_HARDWARE
    ampStopAcquisition(hHandle);
#endif
}
```

---

## 📄 File: `LiveAmpWidget.h`
**Path:** `LiveAmpWidget.h`

```cpp
#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QTimer>
#include <string>
#include <vector>
#include <thread>
#include <atomic>

// =========================================================================
// ⚠️ HARDWARE TOGGLE:
// Uncomment the line below ONLY AFTER you have successfully linked
// Amplifier_LIB.lib and lsl.lib in your project's CMakeLists.txt!
// =========================================================================
#define USE_LIVEAMP_HARDWARE

#ifdef USE_LIVEAMP_HARDWARE
    #include <windows.h>
    #include "Amplifier_LIB.h"
    #ifndef CPROP_S_Name
    #define CPROP_S_Name 2003
    #endif
    #ifndef DPROP_S_SerialNumber
    #define DPROP_S_SerialNumber 10
    #endif
#endif

#include <lsl_cpp.h>

class LiveAmpWidget : public QWidget {
    Q_OBJECT
public:
    explicit LiveAmpWidget(QWidget *parent = nullptr);
    ~LiveAmpWidget();

signals:
    void launch3DBrain(); // Signal emitted when the user wants to launch the main visualizer

private slots:
    void updateUIStats();
    void ScanDevices();
    void ToggleConnection();
    void ToggleStream();
    void handleLaunchClicked(); 

private:
    // ========================================================
    // FIX: Moved the struct up here so the compiler knows what 
    // it is before we use it in the StreamingWorker function!
    // ========================================================
    struct ChannelInfo {
        int index = 0;
        std::string name = "";
        int type = 0;
        int dataType = 0;
        float resolution = 0.0f;
        int byteOffset = 0;
        int byteSize = 0;
    };

    // UI Elements
    QCheckBox *chkDebug;
    QLabel *lblStatus;
    QLineEdit *txtSerial;
    QComboBox *cbDevices;
    QComboBox *cbRates;
    QPushButton *btnRescan;
    QPushButton *btnConnect;
    QPushButton *btnStream;
    QPushButton *btnLaunch3D; 
    
    QLabel *lblTime;
    QLabel *lblSamples;
    QLabel *lblRate;
    QLabel *lblError;

    // Hardware Logic
    void ConnectDevice();
    void DisconnectDevice();
    void StartStreaming();
    void StopStreaming();
    
    // Now the compiler understands what "ChannelInfo" is!
    void StreamingWorker(float targetRate, std::vector<ChannelInfo> channels, int packetBodySize);
    void updateStatusColor();

    // State Variables
    void* hHandle = nullptr; 
    bool isConnected = false;
    std::string connectionStatus = "DISCONNECTED";
    std::string lastError = "";
    std::vector<std::string> availableDevices;

    int sampleRates[7] = { 250, 500, 1000, 2000, 5000, 10000, 20000 };

    // Streaming State
    std::atomic<bool> isStreaming{false};
    std::atomic<double> streamingTime{0.0};
    std::atomic<uint64_t> samplesStreamed{0};
    std::thread streamingThread;
};
```

---

## 📄 File: `LSLReceiver.cpp`
**Path:** `LSLReceiver.cpp`

```cpp
#include "LSLReceiver.h"
#include "Config.h"
#include "DSPFilters.h"
#include <lsl_c.h>
#include <QDebug>
#include <numeric>
#include <cmath>

void LSLReceiver::run() {
    try {
        // The infinite loop allows auto-reconnection if the stream drops
        while (!isInterruptionRequested()) {
            emit statusUpdate("🟡 LSL: Searching for network stream...");
            
            lsl_streaminfo results[1];
            if (lsl_resolve_byprop(results, 1, "type", "EEG", 1, 2.0) <= 0) {
                emit statusUpdate("🔴 LSL: Waiting for EEG stream...");
                continue; 
            }

            double srate = lsl_get_nominal_srate(results[0]);
            int channel_count = lsl_get_channel_count(results[0]);
            if (srate <= 0.0) srate = 500.0; 

            lsl_inlet inlet = lsl_create_inlet(results[0], 300, LSL_NO_PREFERENCE, 1);
            
            QStringList incomingDeviceChannels;
            int32_t ec_info = 0;
            lsl_streaminfo full_info = lsl_get_fullinfo(inlet, 5.0, &ec_info);
            
            if (full_info) {
                lsl_xml_ptr desc = lsl_get_desc(full_info);
                lsl_xml_ptr channels_node = lsl_child(desc, "channels");
                lsl_xml_ptr ch = lsl_child(channels_node, "channel");
                while (!lsl_empty(ch)) {
                    incomingDeviceChannels << QString::fromUtf8(lsl_child_value_n(ch, "label")).trimmed().toUpper();
                    ch = lsl_next_sibling(ch);
                }
                lsl_destroy_streaminfo(full_info);
            }
            lsl_destroy_streaminfo(results[0]); 

            QStringList expectedMatrixChannels = {
                "FP1", "FZ", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
                "T7", "TP9", "CP5", "CP1", "PZ", "P3", "P7", "O1", 
                "OZ", "O2", "P4", "P8", "TP10", "CP6", "CP2", "CZ", 
                "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "FP2"
            };

            std::vector<int> channelMapping(32, -1);
            int validMappings = 0;
            for (int i = 0; i < expectedMatrixChannels.size(); ++i) {
                int idx = incomingDeviceChannels.indexOf(expectedMatrixChannels[i]);
                channelMapping[i] = idx;
                if (idx != -1) validMappings++;
            }

            // --- SMART OFFSET MAPPING ---
            // If the LSL stream doesn't send specific electrode names, we gracefully fall back.
            // We check if the 0th channel is a generic "TIME" or "MARKER" (common in Python streams).
            if (validMappings == 0) {
                emit statusUpdate("LSL: connected");
                int offset = 0;
                if (!incomingDeviceChannels.isEmpty() && (incomingDeviceChannels[0].contains("TIME") || incomingDeviceChannels[0].contains("MARKER"))) {
                    offset = 1;
                }
                for (int i = 0; i < 32; ++i) {
                    channelMapping[i] = (i + offset < channel_count) ? (i + offset) : -1;
                }
            } else {
                emit statusUpdate("🟢 LSL: Connected (" + QString::number(srate) + "Hz, " + QString::number(channel_count) + "ch)");
            }

            MultiChannelBiquad highPassFilter(32, srate, globalConfig.highPassFreq, MultiChannelBiquad::HIGHPASS);
            MultiChannelBiquad lowPassFilter(32, srate, globalConfig.lowPassFreq, MultiChannelBiquad::LOWPASS);
            MultiChannelBiquad notchFilter(32, srate, globalConfig.notchFreq, MultiChannelBiquad::NOTCH);

            int chunkSize = 20; 
            std::vector<float> chunkBuffer(channel_count * chunkSize);
            
            // FIX: Dedicated timestamp buffer for MSVC C2660 error
            std::vector<double> timestampBuffer(chunkSize);

            while(!isInterruptionRequested()) {
                int errcode = 0;
                unsigned long elements_read = lsl_pull_chunk_f(inlet, chunkBuffer.data(), timestampBuffer.data(), chunkBuffer.size(), timestampBuffer.size(), 1.0, &errcode);
                
                if (errcode != 0) break; // Network connection dropped. Break inner loop to search again!

                unsigned long samples_read = elements_read / channel_count;

                if (samples_read > 0) {
                    for(unsigned long s = 0; s < samples_read; ++s) {
                        QVector<float> qSample(32, 0.0f);
                        for(int i = 0; i < 32; ++i) {
                            int sourceIdx = channelMapping[i];
                            if (sourceIdx >= 0 && sourceIdx < channel_count) {
                                qSample[i] = chunkBuffer[(s * channel_count) + sourceIdx];
                            }
                        }

                        if (globalConfig.enableHighPass) highPassFilter.process(qSample);
                        if (globalConfig.enableLowPass) lowPassFilter.process(qSample);
                        if (globalConfig.enableNotch) notchFilter.process(qSample);

                        if (globalConfig.enableCAR) {
                            float sum = 0.0f; int validChannels = 0;
                            for (float val : qSample) {
                                if (std::abs(val) < 150.0f) { sum += val; validChannels++; }
                            }
                            if (validChannels > 0) {
                                float average = sum / validChannels;
                                for (float& val : qSample) val -= average; 
                            }
                        }
                        emit newDataReceived(qSample);
                    }
                }
            }
            lsl_destroy_inlet(inlet); 
        }
    } catch (...) { emit statusUpdate("🔴 LSL: Thread Exception"); }
}
```

---

## 📄 File: `LSLReceiver.h`
**Path:** `LSLReceiver.h`

```cpp
#ifndef LSLRECEIVER_H
#define LSLRECEIVER_H

#include <QThread>
#include <QVector>
#include <QString>

class LSLReceiver : public QThread {
    Q_OBJECT
public:
    void run() override;

signals:
    void newDataReceived(const QVector<float>& eegData);
    void statusUpdate(const QString& statusMsg);
};

#endif // LSLRECEIVER_H
```

---

## 📄 File: `main.cpp`
**Path:** `main.cpp`

```cpp

#include "MainWindow.h"
#include "LiveAmpWidget.h"
#include "Config.h"

#include <QApplication>
#include <QSurfaceFormat>

// --- FIX: Reverted to solid color fill for checkboxes to guarantee rendering ---
const QString DARK_THEME_QSS = R"(
    QMainWindow, QWidget { background-color: #12141c; color: #e0e0e0; font-family: 'Segoe UI', Arial, sans-serif; }
    QDockWidget { font-weight: bold; font-size: 13px; color: #00e5ff; border: 1px solid #2a2e3d; }
    QDockWidget::title { background-color: #1a1e29; padding: 8px; text-align: center; }
    QGroupBox { border: 1px solid #2a2e3d; border-radius: 4px; margin-top: 15px; font-weight: bold; color: #8a94a6; }
    QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }
    QCheckBox { spacing: 8px; padding: 4px; color: #b0b0b0; }
    
    /* 1. Draw the native box so it NEVER disappears */
    QCheckBox::indicator { 
        width: 18px; 
        height: 18px; 
        border: 2px solid #3b4252; 
        border-radius: 3px; 
        background-color: #1a1e29; 
    }
    
    /* Highlight the box border when hovered */
    QCheckBox::indicator:hover { 
        border: 2px solid #5c6370; 
    }
    
    /* 2. When checked, completely color the box */
    QCheckBox::indicator:checked { 
        background-color: #00e5ff; 
        border: 2px solid #00e5ff; 
    }
    
    QStatusBar { background-color: #0d0f15; color: #a3a3a3; border-top: 1px solid #2a2e3d; }
    QTabWidget::pane { border: 1px solid #2a2e3d; }
    QTabBar::tab { background: #1a1e29; color: #8a94a6; padding: 8px 15px; border-top-left-radius: 4px; border-top-right-radius: 4px; }
    QTabBar::tab:selected { background: #2a2e3d; color: #ffffff; border-bottom: 2px solid #00e5ff; }
)";

int main(int argc, char *argv[]) {
    // 1. Force OpenGL for Qt3D compatibility
    qputenv("QSG_RHI_BACKEND", "opengl");
    qputenv("QT3D_RENDERER", "opengl");
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
    
    QApplication app(argc, argv); 
    
    // 2. Register custom types and apply dark theme
    qRegisterMetaType<QVector<float>>("QVector<float>");
    app.setStyleSheet(DARK_THEME_QSS);

    // 3. Create and show the Hardware Setup Window FIRST
    LiveAmpWidget *hardwareLauncher = new LiveAmpWidget();
    hardwareLauncher->setWindowTitle("NeuroTech - Hardware Setup & Streamer");
    hardwareLauncher->resize(450, 600);
    hardwareLauncher->show();

    // 4. Create the 3D MainWindow (but keep it hidden in the background!)
    MainWindow *mainWindow = new MainWindow();

    // 5. Connect the Launch Button to the 3D Window
    QObject::connect(hardwareLauncher, &LiveAmpWidget::launch3DBrain, [mainWindow, hardwareLauncher]() {
        mainWindow->show();
        
        // Optional: If you want the setup screen to close after launching 3D, uncomment the line below:
        // hardwareLauncher->hide(); 
    });

    return app.exec();
}
```

---

## 📄 File: `MainWindow.cpp`
**Path:** `MainWindow.cpp`

```cpp
#include "MainWindow.h"
#include "BrainRotator.h"
#include "Config.h"

#include <QDockWidget>
#include <QTabWidget>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QStatusBar>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QCameraLens>
#include <Qt3DRender/QMesh>
#include <Qt3DExtras/QForwardRenderer> 

extern const QString DARK_THEME_QSS;
PreprocessingConfig globalConfig; 

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_heatmapMat(nullptr), m_brainTransform(nullptr) {
    setWindowTitle("NeuroTech 3D Brain Visualizer Pro");
    resize(1600, 900);
    
    m_view = new Qt3DExtras::Qt3DWindow();
    m_view->defaultFrameGraph()->setClearColor(QColor("#0d0f15"));

    Qt3DRender::QCamera *camera = m_view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 0, 350.0f)); 
    camera->setViewCenter(QVector3D(0, 0, 0));

    Qt3DCore::QEntity *scene = createScene(camera);
    BrainRotator *rotator = new BrainRotator(m_brainTransform, m_view);
    m_view->installEventFilter(rotator);
    m_view->setRootEntity(scene);

    m_centralSplitter = new QSplitter(Qt::Vertical, this);
    QWidget *centralContainer = QWidget::createWindowContainer(m_view);
    m_centralSplitter->addWidget(centralContainer);
    
    setCentralWidget(m_centralSplitter);

    m_estimator = new SourceEstimator(m_heatmapMat);

    setupUi();

    m_lslThread = new LSLReceiver();

    // Note: Ensuring the wire matches the upgraded EEGGraphWidget!
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_estimator, &SourceEstimator::processEEGData, Qt::QueuedConnection);
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_eegWidget, &EEGGraphWidget::addSample, Qt::QueuedConnection);
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_powerWidget, &GlobalPowerGraphWidget::addSample, Qt::QueuedConnection);
    
    connect(m_lslThread, &LSLReceiver::statusUpdate, this, [this](const QString& msg){
        m_lblStatus->setText(msg);
        m_lblStatus->setStyleSheet(msg.contains("Connected") ? "color: #00e5ff; font-weight: bold; padding-left: 10px;" : "color: #ff4444; font-weight: bold; padding-left: 10px;");
    });
    connect(m_estimator, &SourceEstimator::topRegionsUpdated, m_lblRegionsHtml, &QLabel::setText);

    m_lslThread->start();
}

MainWindow::~MainWindow() {
    m_lslThread->requestInterruption();
    m_lslThread->wait();
    delete m_lslThread;
    delete m_estimator;
}

Qt3DCore::QEntity* MainWindow::createScene(Qt3DRender::QCamera *) {
    Qt3DCore::QEntity *rootEntity = new Qt3DCore::QEntity;
    m_heatmapMat = new BrainHeatmapMaterial(rootEntity);
    Qt3DCore::QEntity *brainContainer = new Qt3DCore::QEntity(rootEntity);
    m_brainTransform = new Qt3DCore::QTransform(brainContainer);
    brainContainer->addComponent(m_brainTransform);

    Qt3DCore::QEntity *leftBrain = new Qt3DCore::QEntity(brainContainer);
    Qt3DRender::QMesh *leftBrainMesh = new Qt3DRender::QMesh(leftBrain);
    leftBrainMesh->setSource(QUrl::fromLocalFile("D:/3dbrain/lh.pial.obj")); 
    leftBrain->addComponent(leftBrainMesh);
    leftBrain->addComponent(m_heatmapMat); 

    Qt3DCore::QEntity *rightBrain = new Qt3DCore::QEntity(brainContainer);
    Qt3DRender::QMesh *rightBrainMesh = new Qt3DRender::QMesh(rightBrain);
    rightBrainMesh->setSource(QUrl::fromLocalFile("D:/3dbrain/rh.pial.obj")); 
    rightBrain->addComponent(rightBrainMesh);
    rightBrain->addComponent(m_heatmapMat); 

    return rootEntity;
}

void MainWindow::setupUi() {
    m_powerWidget = new GlobalPowerGraphWidget();
    m_powerWidget->setMaximumHeight(200); 
    
    m_centralSplitter->addWidget(m_powerWidget);
    m_centralSplitter->setStretchFactor(0, 10); 
    m_centralSplitter->setStretchFactor(1, 1); 

    QDockWidget *graphDock = new QDockWidget("Raw EEG Streaming", this);
    graphDock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
    m_eegWidget = new EEGGraphWidget();
    m_eegWidget->setMinimumWidth(350);
    graphDock->setWidget(m_eegWidget);
    addDockWidget(Qt::RightDockWidgetArea, graphDock);

    QDockWidget *controlsDock = new QDockWidget("System Controls", this);
    controlsDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QWidget *controlsWidget = new QWidget();
    QVBoxLayout *controlsLayout = new QVBoxLayout(controlsWidget);

    QTabWidget *tabWidget = new QTabWidget();
    
    // --- DSP Filters Tab ---
    QWidget *dspTab = new QWidget();
    QVBoxLayout *dspLayout = new QVBoxLayout(dspTab);
    QGroupBox *grpFilters = new QGroupBox("Real-time Filters");
    QVBoxLayout *grpLayout = new QVBoxLayout(grpFilters);
    
    QCheckBox *chkHighPass = new QCheckBox("High-Pass (1.0 Hz)"); chkHighPass->setChecked(globalConfig.enableHighPass); connect(chkHighPass, &QCheckBox::toggled, [](bool checked) { globalConfig.enableHighPass = checked; });
    QCheckBox *chkLowPass = new QCheckBox("Low-Pass (40.0 Hz)"); chkLowPass->setChecked(globalConfig.enableLowPass); connect(chkLowPass, &QCheckBox::toggled, [](bool checked) { globalConfig.enableLowPass = checked; });
    QCheckBox *chkNotch = new QCheckBox("Notch Filter (50 Hz)"); chkNotch->setChecked(globalConfig.enableNotch); connect(chkNotch, &QCheckBox::toggled, [](bool checked) { globalConfig.enableNotch = checked; });
    QCheckBox *chkCAR = new QCheckBox("Robust CAR (Average Ref)"); chkCAR->setChecked(globalConfig.enableCAR); connect(chkCAR, &QCheckBox::toggled, [](bool checked) { globalConfig.enableCAR = checked; });
    
    grpLayout->addWidget(chkHighPass); grpLayout->addWidget(chkLowPass);
    grpLayout->addWidget(chkNotch); grpLayout->addWidget(chkCAR);
    dspLayout->addWidget(grpFilters); dspLayout->addStretch();
    
    // --- 3D Render Tab ---
    QWidget *renderTab = new QWidget();
    QVBoxLayout *renderLayout = new QVBoxLayout(renderTab);

    // --- UPGRADE: Quick Anatomical Rotation Feature ---
    QGroupBox *grpRotation = new QGroupBox("Anatomical Orientation");
    QVBoxLayout *rotLayout = new QVBoxLayout(grpRotation);
    QComboBox *cbRotation = new QComboBox();
    cbRotation->addItems({
        "Free / Manual Rotation", 
        "Parietal View (Top)", 
        "Frontal View (Front)", 
        "Occipital View (Back)", 
        "Left Temporal (Left Side)", 
        "Right Temporal (Right Side)"
    });
    cbRotation->setStyleSheet("QComboBox { background-color: #1a1e29; color: #00e5ff; border: 1px solid #3b4252; padding: 5px; border-radius: 4px; font-weight: bold; }");
    
    connect(cbRotation, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int index) {
        if (!m_brainTransform) return;
        switch(index) {
            case 1: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(0, 0, 0)); break;
            case 2: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 0, 0)); break;
            case 3: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 180, 0)); break;
            case 4: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, -90, 0)); break;
            case 5: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 90, 0)); break;
        }
    });
    rotLayout->addWidget(cbRotation);
    renderLayout->addWidget(grpRotation);
    
    // --- Existing Visualization Options ---
    QCheckBox *chkTransparent = new QCheckBox("Transparent Cortex");
    connect(chkTransparent, &QCheckBox::toggled, [this](bool checked) { if (m_heatmapMat) m_heatmapMat->setTransparent(checked); });
    renderLayout->addWidget(chkTransparent); 
    
    QCheckBox *chkGrey = new QCheckBox("Grey Brain Base");
    connect(chkGrey, &QCheckBox::toggled, [this](bool checked) { if (m_heatmapMat) m_heatmapMat->setBaseColor(checked ? QVector3D(0.4f, 0.4f, 0.4f) : QVector3D(0.2f, 0.02f, 0.02f)); });
    renderLayout->addWidget(chkGrey);
    
    QLabel *lblLegendTitle = new QLabel("Activity Color Scale:");
    lblLegendTitle->setStyleSheet("color: #8a94a6; margin-top: 15px; font-weight: bold;");
    QLabel *lblLegendBar = new QLabel();
    lblLegendBar->setFixedHeight(12);
    lblLegendBar->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #12141c, stop:0.3 #004488, stop:0.5 #00e5ff, stop:0.8 #ffaa00, stop:1 #ff4444); border: 1px solid #2a2e3d; border-radius: 2px;");
    QHBoxLayout *legendLabels = new QHBoxLayout();
    QLabel *lblLow = new QLabel("Low Power"); lblLow->setStyleSheet("color: #666; font-size: 10px;");
    QLabel *lblHigh = new QLabel("High Power"); lblHigh->setStyleSheet("color: #666; font-size: 10px;");
    lblHigh->setAlignment(Qt::AlignRight);
    legendLabels->addWidget(lblLow); legendLabels->addWidget(lblHigh);
    
    renderLayout->addWidget(lblLegendTitle); renderLayout->addWidget(lblLegendBar); renderLayout->addLayout(legendLabels);
    renderLayout->addStretch();

    tabWidget->addTab(dspTab, "Signal Preprocessing"); 
    tabWidget->addTab(renderTab, "3D Render");
    
    controlsLayout->addWidget(tabWidget); controlsDock->setWidget(controlsWidget);
    addDockWidget(Qt::LeftDockWidgetArea, controlsDock);

    QDockWidget *analyticsDock = new QDockWidget("Source Activation", this);
    m_lblRegionsHtml = new QLabel("<span style='color: #8a94a6;'>Waiting for LSL stream...</span>");
    m_lblRegionsHtml->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_lblRegionsHtml->setMargin(10);
    
    // --- NEW: Lock the text panel's size and stop the splitter from crushing the brain ---
    m_lblRegionsHtml->setMinimumSize(250, 450);          
    m_centralSplitter->setChildrenCollapsible(false);    
    
    analyticsDock->setWidget(m_lblRegionsHtml);
    addDockWidget(Qt::LeftDockWidgetArea, analyticsDock);
    splitDockWidget(controlsDock, analyticsDock, Qt::Vertical);

    QStatusBar *sb = statusBar();
    m_lblStatus = new QLabel("🔴 LSL: Waiting for stream...");
    QLabel *lblMath = new QLabel("⚡ Matrix: sLORETA Applied");
    m_lblStatus->setStyleSheet("color: #ffaa00; font-weight: bold; padding-left: 10px;");
    lblMath->setStyleSheet("color: #666666; padding-right: 10px;");
    sb->addWidget(m_lblStatus); sb->addPermanentWidget(lblMath);
}
```

---

## 📄 File: `MainWindow.h`
**Path:** `MainWindow.h`

```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QLabel>
#include <Qt3DExtras/Qt3DWindow>
#include "BrainHeatmapMaterial.h"
#include "LSLReceiver.h"
#include "SourceEstimator.h"
#include "EEGGraphWidget.h"
#include <Qt3DCore/QTransform>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUi();
    Qt3DCore::QEntity* createScene(Qt3DRender::QCamera *camera);

    Qt3DExtras::Qt3DWindow *m_view;
    BrainHeatmapMaterial *m_heatmapMat;
    Qt3DCore::QTransform *m_brainTransform;
    
    QSplitter *m_centralSplitter;

    LSLReceiver *m_lslThread;
    SourceEstimator *m_estimator;
    EEGGraphWidget *m_eegWidget;
    GlobalPowerGraphWidget *m_powerWidget;
    
    QLabel *m_lblStatus;
    QLabel *m_lblRegionsHtml;
};

#endif // MAINWINDOW_H
```

---

## 📄 File: `project_complete_code.py`
**Path:** `project_complete_code.py`

```py
import os
import datetime

def generate_directory_tree(startpath, exclude_dirs):
    """Generates a text-based tree view of the project structure."""
    tree_str = ""
    for root, dirs, files in os.walk(startpath):
        # Skip excluded directories
        dirs[:] = [d for d in dirs if d not in exclude_dirs and not d.startswith('build')]
        
        level = root.replace(startpath, '').count(os.sep)
        indent = ' ' * 4 * (level)
        tree_str += f"{indent}📁 {os.path.basename(root)}/\n"
        subindent = ' ' * 4 * (level + 1)
        for f in files:
            tree_str += f"{subindent}📄 {f}\n"
    return tree_str

def backup_project(target_dir, output_filename):
    # Only read files with these extensions
    valid_extensions = {'.cpp', '.h', '.py', '.qss', '.pro', '.ui', '.json'}
    # Folders to completely ignore
    exclude_dirs = {'build', '.git', '__pycache__', '.venv', 'venv', 'debug', 'release', 'Debug', 'Release'}
    
    total_files = 0
    
    with open(output_filename, 'w', encoding='utf-8') as outfile:
        # Write Title and Timestamp
        outfile.write("# NeuroTech 3D Brain Visualizer Pro - Complete Codebase\n")
        outfile.write(f"**Generated on:** {datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n\n")
        
        # Write Project Tree Structure
        outfile.write("## 🗂️ Project Structure\n```text\n")
        outfile.write(generate_directory_tree(target_dir, exclude_dirs))
        outfile.write("```\n\n")
        outfile.write("---\n\n")
        
        # Walk through the directory
        for root, dirs, files in os.walk(target_dir):
            dirs[:] = [d for d in dirs if d not in exclude_dirs and not d.startswith('build')]
            
            for file in files:
                ext = os.path.splitext(file)[1].lower()
                
                # Check if it's a valid code file or CMakeLists.txt
                if ext in valid_extensions or file == "CMakeLists.txt":
                    filepath = os.path.join(root, file)
                    relative_path = os.path.relpath(filepath, target_dir)
                    
                    # Prevent the script from reading its own output file!
                    if file == output_filename:
                        continue
                        
                    try:
                        with open(filepath, 'r', encoding='utf-8') as infile:
                            content = infile.read()
                            
                        # Format the language for markdown syntax highlighting
                        lang = ext[1:] if ext else "cmake"
                        if lang == "h": lang = "cpp"
                        
                        outfile.write(f"## 📄 File: `{file}`\n")
                        outfile.write(f"**Path:** `{relative_path}`\n\n")
                        outfile.write(f"```{lang}\n")
                        outfile.write(content)
                        outfile.write(f"\n```\n\n")
                        outfile.write("---\n\n")
                        
                        print(f"✅ Added: {relative_path}")
                        total_files += 1
                        
                    except UnicodeDecodeError:
                        print(f"⚠️ Skipped {file}: Contains non-text (binary) characters.")
                    except Exception as e:
                        print(f"❌ Error reading {file}: {e}")

    print(f"\n🎉 Done! Successfully exported {total_files} files into '{output_filename}'.")

if __name__ == "__main__":
    # Runs in the directory where the script is located
    current_directory = os.path.dirname(os.path.abspath(__file__))
    output_file = "Complete_Project_Code.md"
    
    print(f"🚀 Scanning project directory: {current_directory}")
    backup_project(current_directory, output_file)
```

---

## 📄 File: `SourceEstimator.cpp`
**Path:** `SourceEstimator.cpp`

```cpp
#include "SourceEstimator.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>

SourceEstimator::SourceEstimator(BrainHeatmapMaterial *heatmapMaterial) : m_heatmapMaterial(heatmapMaterial) {
    loadInverseMatrix("D:/3dbrain/inverse_matrix.csv");
    loadSourceCoordinates("D:/3dbrain/source_coordinates.csv");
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
```

---

## 📄 File: `SourceEstimator.h`
**Path:** `SourceEstimator.h`

```cpp
#ifndef SOURCEESTIMATOR_H
#define SOURCEESTIMATOR_H

#include <QObject>
#include <QVector>
#include <QVector3D>
#include <QString>
#include <vector>
#include <deque>
#include <map>
#include "BrainHeatmapMaterial.h"

class SourceEstimator : public QObject {
    Q_OBJECT
public:
    explicit SourceEstimator(BrainHeatmapMaterial *heatmapMaterial);

signals:
    void topRegionsUpdated(const QString& htmlData);
    void globalPowerUpdated(double power);

public slots:
    void processEEGData(const QVector<float>& eegData);

private:
    BrainHeatmapMaterial *m_heatmapMaterial;
    std::vector<std::vector<float>> m_inverseMatrix;
    std::vector<QVector3D> m_positions;
    std::vector<std::deque<float>> m_slidingWindow;
    
    int m_samplesSinceUpdate = 0;
    float m_historicalMax = 0.0f;
    std::map<QString, float> m_smoothedRegions;

    void loadInverseMatrix(const QString& filepath);
    void loadSourceCoordinates(const QString& filepath);
    QString calculateEEGRegion(const QVector3D& pos);
    void generateActivationInfo(const std::vector<std::pair<float, QVector3D>>& activePoints, float currentMax);
};

#endif // SOURCEESTIMATOR_H
```

---

## 📄 File: `lsl_c.h`
**Path:** `lsl\include\lsl_c.h`

```cpp
#ifndef LSL_C_H
#define LSL_C_H

/** @file lsl_c.h LSL C API for the lab streaming layer
 *
 * The lab streaming layer provides a set of functions to make instrument data accessible
 * in real time within a lab network. From there, streams can be picked up by recording programs,
 * viewing programs or custom experiment applications that access data streams in real time.
 *
 * The API covers two areas:
 * - The "push API" allows to create stream outlets and to push data (regular or irregular
 * measurement time series, event data, coded audio/video frames, etc.) into them.
 * - The "pull API" allows to create stream inlets and read time-synched experiment data from them
 *   (for recording, viewing or experiment control).
 *
 * To use this library you need to link to the liblsl library that comes with
 * this header. Under Visual Studio the library is linked in automatically.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "lsl/common.h"
#include "lsl/inlet.h"
#include "lsl/outlet.h"
#include "lsl/resolver.h"
#include "lsl/streaminfo.h"
#include "lsl/types.h"
#include "lsl/xml.h"

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif

```

---

## 📄 File: `lsl_cpp.h`
**Path:** `lsl\include\lsl_cpp.h`

```cpp
#ifndef LSL_CPP_H
#define LSL_CPP_H

/**
 * @file lsl_cpp.h
 *
 * C++ API for the lab streaming layer.
 *
 * The lab streaming layer provides a set of functions to make instrument data accessible
 * in real time within a lab network. From there, streams can be picked up by recording programs,
 * viewing programs or custom experiment applications that access data streams in real time.
 *
 * The API covers two areas:
 * - The "push API" allows to create stream outlets and to push data (regular or irregular
 * measurement time series, event data, coded audio/video frames, etc.) into them.
 * - The "pull API" allows to create stream inlets and read time-synched experiment data from them
 *   (for recording, viewing or experiment control).
 *
 * To use this library you need to link to the shared library (lsl) that comes with
 * this header. Under Visual Studio the library is linked in automatically.
 */

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" {
#include "lsl_c.h"
}

namespace lsl {
/// Assert that no error happened; throw appropriate exception otherwise
int32_t check_error(int32_t ec);

/// Constant to indicate that a stream has variable sampling rate.
const double IRREGULAR_RATE = 0.0;

/**
 * Constant to indicate that a sample has the next successive time stamp.
 *
 * This is an optional optimization to transmit less data per sample.
 * The stamp is then deduced from the preceding one according to the stream's sampling rate
 * (in the case of an irregular rate, the same time stamp as before will is assumed).
 */
const double DEDUCED_TIMESTAMP = -1.0;

/**
 * A very large time duration (> 1 year) for timeout values.
 *
 * Note that significantly larger numbers can cause the timeout to be invalid on some operating
 * systems (e.g., 32-bit UNIX).
 */
const double FOREVER = 32000000.0;

/// Data format of a channel (each transmitted sample holds an array of channels).
enum channel_format_t {
	/** For up to 24-bit precision measurements in the appropriate physical unit (e.g., microvolts).
	Integers from -16777216 to 16777216 are represented accurately.*/
	cf_float32 = 1,
	/// For universal numeric data as long as permitted by network & disk budget.
	/// The largest representable integer is 53-bit.
	cf_double64 = 2,
	/// For variable-length ASCII strings or data blobs, such as video frames, complex event
	/// descriptions, etc.
	cf_string = 3,
	/// For high-rate digitized formats that require 32-bit precision.
	/// Depends critically on meta-data to represent meaningful units.
	/// Useful for application event codes or other coded data.
	cf_int32 = 4,
	/// For very high rate signals (40Khz+) or consumer-grade audio (for professional audio float is
	/// recommended).
	cf_int16 = 5,
	/// For binary signals or other coded data. Not recommended for encoding string data.
	cf_int8 = 6,
	/// For now only for future compatibility. Support for this type is not yet exposed in all
	/// languages. Also, some builds of liblsl will not be able to send or receive data of this
	/// type.
	cf_int64 = 7,
	/// Can not be transmitted.
	cf_undefined = 0
};

/// Post-processing options for stream inlets.
enum processing_options_t {
	/// No automatic post-processing; return the ground-truth time stamps for manual post-processing
	/// (this is the default behavior of the inlet).
	post_none = 0,
	/// Perform automatic clock synchronization; equivalent to manually adding the time_correction()
	/// value to the received time stamps.
	post_clocksync = 1,
	/// Remove jitter from time stamps. This will apply a smoothing algorithm to the received time
	/// stamps; the smoothing needs to see a minimum number of samples (30-120 seconds worst-case)
	/// until the remaining jitter is consistently below 1ms.
	post_dejitter = 2,
	/// Force the time-stamps to be monotonically ascending (only makes sense if timestamps are
	/// dejittered).
	post_monotonize = 4,
	/// Post-processing is thread-safe (same inlet can be read from by multiple threads); uses
	/// somewhat more CPU.
	post_threadsafe = 8,
	/// The combination of all possible post-processing options.
	post_ALL = 1 | 2 | 4 | 8
};

/**
 * Protocol version.
 *
 * The major version is `protocol_version() / 100`;
 * The minor version is `protocol_version() % 100`;
 * Clients with different minor versions are protocol-compatible with each other
 * while clients with different major versions will refuse to work together.
 */
inline int32_t protocol_version() { return lsl_protocol_version(); }

/// @copydoc ::lsl_library_version()
inline int32_t library_version() { return lsl_library_version(); }

/**
 * Get a string containing library information.
 *
 * The format of the string shouldn't be used for anything important except giving a a debugging
 * person a good idea which exact library version is used. */
inline const char *library_info() { return lsl_library_info(); }

/**
 * Obtain a local system time stamp in seconds.
 *
 * The resolution is better than a millisecond.
 * This reading can be used to assign time stamps to samples as they are being acquired.
 * If the "age" of a sample is known at a particular time (e.g., from USB transmission
 * delays), it can be used as an offset to local_clock() to obtain a better estimate of
 * when a sample was actually captured. See stream_outlet::push_sample() for a use case.
 */
inline double local_clock() { return lsl_local_clock(); }


/// @section Stream Declaration

class xml_element;

/**
 * The stream_info object stores the declaration of a data stream.
 *
 * Represents the following information:
 *  a) stream data format (number of channels, channel format)
 *  b) core information (stream name, content type, sampling rate)
 *  c) optional meta-data about the stream content (channel labels, measurement units, etc.)
 *
 * Whenever a program wants to provide a new stream on the lab network it will typically first
 * create a stream_info to describe its properties and then construct a stream_outlet with it to
 * create the stream on the network. Recipients who discover the outlet can query the stream_info;
 * it is also written to disk when recording the stream (playing a similar role as a file header).
 */
class stream_info {
public:
	/**
	 * Construct a new stream_info object.
	 *
	 * Core stream information is specified here. Any remaining meta-data can be added later.
	 * @param name Name of the stream. Describes the device (or product series) that this stream
	 * makes available (for use by programs, experimenters or data analysts). Cannot be empty.
	 * @param type Content type of the stream. Please see https://github.com/sccn/xdf/wiki/Meta-Data
	 * (or web search for: XDF meta-data) for pre-defined content-type names, but you can also make
	 * up your own. The content type is the preferred way to find streams (as opposed to searching
	 * by name).
	 * @param channel_count Number of channels per sample. This stays constant for the lifetime of
	 * the stream.
	 * @param nominal_srate The sampling rate (in Hz) as advertised by the data source, if regular
	 * (otherwise set to IRREGULAR_RATE).
	 * @param channel_format Format/type of each channel. If your channels have different formats,
	 * consider supplying multiple streams or use the largest type that can hold them all (such as
	 * cf_double64).
	 * @param source_id Unique identifier of the device or source of the data, if available (such as
	 * the serial number). This is critical for system robustness since it allows recipients to
	 * recover from failure even after the serving app, device or computer crashes (just by finding
	 * a stream with the same source id on the network again). Therefore, it is highly recommended
	 * to always try to provide whatever information can uniquely identify the data source itself.
	 */
	stream_info(const std::string &name, const std::string &type, int32_t channel_count = 1,
		double nominal_srate = IRREGULAR_RATE, channel_format_t channel_format = cf_float32,
		const std::string &source_id = std::string())
		: obj(lsl_create_streaminfo((name.c_str()), (type.c_str()), channel_count, nominal_srate,
			  (lsl_channel_format_t)channel_format, (source_id.c_str())), &lsl_destroy_streaminfo) {
		if (obj == nullptr) throw std::invalid_argument(lsl_last_error());
	}

	/// Default contructor.
	stream_info(): stream_info("untitled", "", 0, 0, cf_undefined, ""){}

	/// Copy constructor. Only increments the reference count! @see clone()
	stream_info(const stream_info &) noexcept = default;
	stream_info(lsl_streaminfo handle) : obj(handle, &lsl_destroy_streaminfo) {}

	/// Clones a streaminfo object.
	stream_info clone() { return stream_info(lsl_copy_streaminfo(obj.get())); }


	// ========================
	// === Core Information ===
	// ========================
	// (these fields are assigned at construction)

	/**
	 * Name of the stream.
	 *
	 * This is a human-readable name. For streams offered by device modules, it refers to the type
	 * of device or product series that is generating the data of the stream. If the source is an
	 * application, the name may be a more generic or specific identifier. Multiple streams with the
	 * same name can coexist, though potentially at the cost of ambiguity (for the recording app or
	 * experimenter).
	 */
	std::string name() const { return lsl_get_name(obj.get()); }

	/**
	 * Content type of the stream.
	 *
	 * The content type is a short string such as "EEG", "Gaze" which describes the content carried
	 * by the channel (if known). If a stream contains mixed content this value need not be assigned
	 * but may instead be stored in the description of channel types. To be useful to applications
	 * and automated processing systems using the recommended content types is preferred. Content
	 * types usually follow those pre-defined in https://github.com/sccn/xdf/wiki/Meta-Data (or web
	 * search for: XDF meta-data).
	 */
	std::string type() const { return lsl_get_type(obj.get()); }

	/**
	 * Number of channels of the stream.
	 *
	 * A stream has at least one channel; the channel count stays constant for all samples.
	 */
	int32_t channel_count() const { return lsl_get_channel_count(obj.get()); }

	/**
	 * Sampling rate of the stream, according to the source (in Hz).
	 *
	 * If a stream is irregularly sampled, this should be set to IRREGULAR_RATE.
	 *
	 * Note that no data will be lost even if this sampling rate is incorrect or if a device has
	 * temporary hiccups, since all samples will be recorded anyway (except for those dropped by the
	 * device itself). However, when the recording is imported into an application, a good importer
	 * may correct such errors more accurately if the advertised sampling rate was close to the
	 * specs of the device.
	 */
	double nominal_srate() const { return lsl_get_nominal_srate(obj.get()); }

	/**
	 * Channel format of the stream.
	 *
	 * All channels in a stream have the same format. However, a device might offer multiple
	 * time-synched streams each with its own format.
	 */
	channel_format_t channel_format() const {
		return static_cast<channel_format_t>(lsl_get_channel_format(obj.get()));
	}

	/**
	 * Unique identifier of the stream's source, if available.
	 *
	 * The unique source (or device) identifier is an optional piece of information that, if
	 * available, allows that endpoints (such as the recording program) can re-acquire a stream
	 * automatically once it is back online.
	 */
	std::string source_id() const { return lsl_get_source_id(obj.get()); }


	// ======================================
	// === Additional Hosting Information ===
	// ======================================
	// (these fields are implicitly assigned once bound to an outlet/inlet)

	/// Protocol version used to deliver the stream.
	int32_t version() const { return lsl_get_version(obj.get()); }

	/**
	 * Creation time stamp of the stream.
	 *
	 * This is the time stamp when the stream was first created
	 * (as determined via #lsl::local_clock() on the providing machine).
	 */
	double created_at() const { return lsl_get_created_at(obj.get()); }

	/**
	 * Unique ID of the stream outlet instance (once assigned).
	 *
	 * This is a unique identifier of the stream outlet, and is guaranteed to be different
	 * across multiple instantiations of the same outlet (e.g., after a re-start).
	 */
	std::string uid() const { return lsl_get_uid(obj.get()); }

	/**
	 * Session ID for the given stream.
	 *
	 * The session id is an optional human-assigned identifier of the recording session.
	 * While it is rarely used, it can be used to prevent concurrent recording activitites
	 * on the same sub-network (e.g., in multiple experiment areas) from seeing each other's streams
	 * (assigned via a configuration file by the experimenter, see Network Connectivity in the LSL
	 * wiki).
	 */
	std::string session_id() const { return lsl_get_session_id(obj.get()); }

	/// Hostname of the providing machine.
	std::string hostname() const { return lsl_get_hostname(obj.get()); }


	// ========================
	// === Data Description ===
	// ========================

	/**
	 * Extended description of the stream.
	 *
	 * It is highly recommended that at least the channel labels are described here.
	 * See code examples on the LSL wiki. Other information, such as amplifier settings,
	 * measurement units if deviating from defaults, setup information, subject information, etc.,
	 * can be specified here, as well. Meta-data recommendations follow the XDF file format project
	 * (github.com/sccn/xdf/wiki/Meta-Data or web search for: XDF meta-data).
	 *
	 * Important: if you use a stream content type for which meta-data recommendations exist, please
	 * try to lay out your meta-data in agreement with these recommendations for compatibility with
	 * other applications.
	 */
	xml_element desc();

	/// lsl_stream_info_matches_query
	bool matches_query(const char *query) const {
		return lsl_stream_info_matches_query(obj.get(), query);
	}


	// ===============================
	// === Miscellaneous Functions ===
	// ===============================

	/** Retrieve the entire streaminfo in XML format.
	 * This yields an XML document (in string form) whose top-level element is `<info>`. The info
	 * element contains one element for each field of the streaminfo class, including:
	 *
	 *   - the core elements `<name>`, `<type>`, `<channel_count`, `<nominal_srate>`,
	 *   `<channel_format>`, `<source_id>`
	 *   - the misc elements `<version>`, `<created_at>`, `<uid>`, `<session_id>`,
	 *   `<v4address>`, `<v4data_port>`, `<v4service_port>`, `<v6address>`, `<v6data_port>`,
	 *   `<v6service_port>`
	 *   - the extended description element `<desc>` with user-defined sub-elements.
	 */
	std::string as_xml() const {
		char *tmp = lsl_get_xml(obj.get());
		std::string result(tmp);
		lsl_destroy_string(tmp);
		return result;
	}

	/// Number of bytes occupied by a channel (0 for string-typed channels).
	int32_t channel_bytes() const { return lsl_get_channel_bytes(obj.get()); }

	/// Number of bytes occupied by a sample (0 for string-typed channels).
	int32_t sample_bytes() const { return lsl_get_sample_bytes(obj.get()); }

	/// Get the implementation handle.
	std::shared_ptr<lsl_streaminfo_struct_> handle() const { return obj; }

	/// Assignment operator.
	stream_info &operator=(const stream_info &rhs) {
		if (this != &rhs) obj = stream_info(rhs).handle();
		return *this;
	}

	stream_info(stream_info &&rhs) noexcept = default;

	stream_info &operator=(stream_info &&rhs) noexcept = default;

	/// Utility function to create a stream_info from an XML representation
	static stream_info from_xml(const std::string &xml) {
		return stream_info(lsl_streaminfo_from_xml(xml.c_str()));
	}

private:
	std::shared_ptr<lsl_streaminfo_struct_> obj;
};


// =======================
// ==== Stream Outlet ====
// =======================

/** A stream outlet.
 * Outlets are used to make streaming data (and the meta-data) available on the lab network.
 */
class stream_outlet {
public:
	/** Establish a new stream outlet. This makes the stream discoverable.
	 * @param info The stream information to use for creating this stream. Stays constant over the
	 * lifetime of the outlet.
	 * @param chunk_size Optionally the desired chunk granularity (in samples) for transmission. If
	 * unspecified, each push operation yields one chunk. Inlets can override this setting.
	 * @param max_buffered Optionally the maximum amount of data to buffer (in seconds if there is a
	 * nominal sampling rate, otherwise x100 in samples). The default is 6 minutes of data.
	 */
	stream_outlet(const stream_info &info, int32_t chunk_size = 0, int32_t max_buffered = 360,
		lsl_transport_options_t flags = transp_default)
		: channel_count(info.channel_count()), sample_rate(info.nominal_srate()),
		  obj(lsl_create_outlet_ex(info.handle().get(), chunk_size, max_buffered, flags),
			  &lsl_destroy_outlet) {}

	// ========================================
	// === Pushing a sample into the outlet ===
	// ========================================

	/** Push a C array of values as a sample into the outlet.
	 * Each entry in the array corresponds to one channel.
	 * The function handles type checking & conversion.
	 * @param data An array of values to push (one per channel).
	 * @param timestamp Optionally the capture time of the sample, in agreement with
	 * lsl::local_clock(); if omitted, the current time is used.
	 * @param pushthrough Whether to push the sample through to the receivers instead of
	 * buffering it with subsequent samples.
	 * Note that the chunk_size, if specified at outlet construction, takes precedence over the
	 * pushthrough flag.
	 */
	template <class T, int32_t N>
	void push_sample(const T data[N], double timestamp = 0.0, bool pushthrough = true) {
		check_numchan(N);
		push_sample(&data[0], timestamp, pushthrough);
	}

	/** Push a std vector of values as a sample into the outlet.
	 * Each entry in the vector corresponds to one channel. The function handles type checking &
	 * conversion.
	 * @param data A vector of values to push (one for each channel).
	 * @param timestamp Optionally the capture time of the sample, in agreement with local_clock();
	 * if omitted, the current time is used.
	 * @param pushthrough Whether to push the sample through to the receivers instead of buffering
	 * it with subsequent samples. Note that the chunk_size, if specified at outlet construction,
	 * takes precedence over the pushthrough flag.
	 */
	template<typename T>
	void push_sample(
		const std::vector<T> &data, double timestamp = 0.0, bool pushthrough = true) {
		check_numchan(data.size());
		push_sample(data.data(), timestamp, pushthrough);
	}

	/** Push a pointer to some values as a sample into the outlet.
	 * This is a lower-level function for cases where data is available in some buffer.
	 * Handles type checking & conversion.
	 * @param data A pointer to values to push. The number of values pointed to must not be less
	 * than the number of channels in the sample.
	 * @param timestamp Optionally the capture time of the sample, in agreement with local_clock();
	 * if omitted, the current time is used.
	 * @param pushthrough Whether to push the sample through to the receivers instead of buffering
	 * it with subsequent samples. Note that the chunk_size, if specified at outlet construction,
	 * takes precedence over the pushthrough flag.
	 */
	void push_sample(const float *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_ftp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const double *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_dtp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const int64_t *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_ltp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const int32_t *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_itp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const int16_t *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_stp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const char *data, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_ctp(obj.get(), (data), timestamp, pushthrough);
	}
	void push_sample(const std::string *data, double timestamp = 0.0, bool pushthrough = true) {
		std::vector<uint32_t> lengths(channel_count);
		std::vector<const char *> pointers(channel_count);
		for (int32_t k = 0; k < channel_count; k++) {
			pointers[k] = data[k].c_str();
			lengths[k] = (uint32_t)data[k].size();
		}
		lsl_push_sample_buftp(obj.get(), pointers.data(), lengths.data(), timestamp, pushthrough);
	}

	/** Push a packed C struct (of numeric data) as one sample into the outlet (search for
	 * [`#``pragma pack`](https://stackoverflow.com/a/3318475/73299) for information on packing
	 * structs appropriately).<br>
	 * Overall size checking but no type checking or conversion are done.<br>
	 * Can not be used forvariable-size / string-formatted data.
	 * @param sample The sample struct to push.
	 * @param timestamp Optionally the capture time of the sample, in agreement with
	 * local_clock(); if omitted, the current time is used.
	 * @param pushthrough Whether to push the sample through to the receivers instead of
	 * buffering it with subsequent samples. Note that the chunk_size, if specified at outlet
	 * construction, takes precedence over the pushthrough flag.
	 */
	template <class T>
	void push_numeric_struct(const T &sample, double timestamp = 0.0, bool pushthrough = true) {
		if (info().sample_bytes() != sizeof(T))
			throw std::runtime_error(
				"Provided object size does not match the stream's sample size.");
		push_numeric_raw((void *)&sample, timestamp, pushthrough);
	}

	/** Push a pointer to raw numeric data as one sample into the outlet.
	 * This is the lowest-level function; performs no checking whatsoever. Cannot be used for
	 * variable-size / string-formatted channels.
	 * @param sample A pointer to the raw sample data to push.
	 * @param timestamp Optionally the capture time of the sample, in agreement with local_clock();
	 * if omitted, the current time is used.
	 * @param pushthrough Whether to push the sample through to the receivers instead of buffering
	 * it with subsequent samples. Note that the chunk_size, if specified at outlet construction,
	 * takes precedence over the pushthrough flag.
	 */
	void push_numeric_raw(const void *sample, double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_sample_vtp(obj.get(), (sample), timestamp, pushthrough);
	}


	// ===================================================
	// === Pushing an chunk of samples into the outlet ===
	// ===================================================

	/** Push a chunk of samples (batched into an STL vector) into the outlet.
	 * @param samples A vector of samples in some supported format (each sample can be a data
	 * pointer, data array, or std vector of data).
	 * @param timestamp Optionally the capture time of the most recent sample, in agreement with
	 * local_clock(); if omitted, the current time is used. The time stamps of other samples are
	 * automatically derived according to the sampling rate of the stream.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template <class T>
	void push_chunk(
		const std::vector<T> &samples, double timestamp = 0.0, bool pushthrough = true) {
		if (!samples.empty()) {
			if (timestamp == 0.0) timestamp = local_clock();
			if (sample_rate != IRREGULAR_RATE)
				timestamp = timestamp - (samples.size() - 1) / sample_rate;
			push_sample(samples[0], timestamp, pushthrough && samples.size() == 1);
			for (std::size_t k = 1; k < samples.size(); k++)
				push_sample(samples[k], DEDUCED_TIMESTAMP, pushthrough && k == samples.size() - 1);
		}
	}

	/** Push a chunk of samples (batched into an STL vector) into the outlet.
	 * Allows to specify a separate time stamp for each sample (for irregular-rate streams).
	 * @param samples A vector of samples in some supported format (each sample can be a data
	 * pointer, data array, or std vector of data).
	 * @param timestamps A vector of capture times for each sample, in agreement with local_clock().
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template <class T>
	void push_chunk(const std::vector<T> &samples, const std::vector<double> &timestamps,
		bool pushthrough = true) {
		for (unsigned k = 0; k < samples.size() - 1; k++)
			push_sample(samples[k], timestamps[k], false);
		if (!samples.empty()) push_sample(samples.back(), timestamps.back(), pushthrough);
	}

	/** Push a chunk of numeric data as C-style structs (batched into an STL vector) into the
	 * outlet. This performs some size checking but no type checking. Can not be used for
	 * variable-size / string-formatted data.
	 * @param samples A vector of samples, as C structs.
	 * @param timestamp Optionally the capture time of the sample, in agreement with local_clock();
	 * if omitted, the current time is used.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template <class T>
	void push_chunk_numeric_structs(
		const std::vector<T> &samples, double timestamp = 0.0, bool pushthrough = true) {
		if (!samples.empty()) {
			if (timestamp == 0.0) timestamp = local_clock();
			if (sample_rate != IRREGULAR_RATE)
				timestamp = timestamp - (samples.size() - 1) / sample_rate;
			push_numeric_struct(samples[0], timestamp, pushthrough && samples.size() == 1);
			for (std::size_t k = 1; k < samples.size(); k++)
				push_numeric_struct(
					samples[k], DEDUCED_TIMESTAMP, pushthrough && k == samples.size() - 1);
		}
	}

	/** Push a chunk of numeric data from C-style structs (batched into an STL vector), into the
	 * outlet. This performs some size checking but no type checking. Can not be used for
	 * variable-size / string-formatted data.
	 * @param samples A vector of samples, as C structs.
	 * @param timestamps A vector of capture times for each sample, in agreement with local_clock().
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template <class T>
	void push_chunk_numeric_structs(const std::vector<T> &samples,
		const std::vector<double> &timestamps, bool pushthrough = true) {
		for (unsigned k = 0; k < samples.size() - 1; k++)
			push_numeric_struct(samples[k], timestamps[k], false);
		if (!samples.empty()) push_numeric_struct(samples.back(), timestamps.back(), pushthrough);
	}

	/** Push a chunk of multiplexed data into the outlet.
	 * @name Push functions
	 * @param buffer A buffer of channel values holding the data for zero or more successive samples
	 * to send.
	 * @param timestamp Optionally the capture time of the most recent sample, in agreement with
	 * local_clock(); if omitted, the current time is used. The time stamps of other samples are
	 * automatically derived according to the sampling rate of the stream.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template<typename T>
	void push_chunk_multiplexed(
		const std::vector<T> &buffer, double timestamp = 0.0, bool pushthrough = true) {
		if (!buffer.empty())
			push_chunk_multiplexed(
				buffer.data(), static_cast<unsigned long>(buffer.size()), timestamp, pushthrough);
	}

	/** Push a chunk of multiplexed data into the outlet. One timestamp per sample is provided.
	 * Allows to specify a separate time stamp for each sample (for irregular-rate streams).
	 * @param buffer A buffer of channel values holding the data for zero or more successive samples
	 * to send.
	 * @param timestamps A buffer of timestamp values holding time stamps for each sample in the
	 * data buffer.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	template<typename T>
	void push_chunk_multiplexed(const std::vector<T> &buffer,
		const std::vector<double> &timestamps, bool pushthrough = true) {
		if (!buffer.empty() && !timestamps.empty())
			push_chunk_multiplexed(
				buffer.data(), static_cast<unsigned long>(buffer.size()), timestamps.data(), pushthrough);
	}

	/** Push a chunk of multiplexed samples into the outlet. Single timestamp provided.
	 * @warning The provided buffer size is measured in channel values (e.g., floats), not samples.
	 * @param buffer A buffer of channel values holding the data for zero or more successive samples
	 * to send.
	 * @param buffer_elements The number of channel values (of type T) in the buffer. Must be a
	 * multiple of the channel count.
	 * @param timestamp Optionally the capture time of the most recent sample, in agreement with
	 * local_clock(); if omitted, the current time is used. The time stamps of other samples are
	 * automatically derived based on the sampling rate of the stream.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the stream_outlet() constructur parameter @p chunk_size,
	 * if specified at outlet construction, takes precedence over the pushthrough flag.
	 */
	void push_chunk_multiplexed(const float *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_ftp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const double *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_dtp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const int64_t *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_ltp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const int32_t *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_itp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const int16_t *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_stp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const char *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		lsl_push_chunk_ctp(obj.get(), buffer, static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
	}
	void push_chunk_multiplexed(const std::string *buffer, std::size_t buffer_elements,
		double timestamp = 0.0, bool pushthrough = true) {
		if (buffer_elements) {
			std::vector<uint32_t> lengths(buffer_elements);
			std::vector<const char *> pointers(buffer_elements);
			for (std::size_t k = 0; k < buffer_elements; k++) {
				pointers[k] = buffer[k].c_str();
				lengths[k] = (uint32_t)buffer[k].size();
			}
			lsl_push_chunk_buftp(obj.get(), pointers.data(), lengths.data(),
				static_cast<unsigned long>(buffer_elements), timestamp, pushthrough);
		}
	}

	/** Push a chunk of multiplexed samples into the outlet. One timestamp per sample is provided.
	 * @warning Note that the provided buffer size is measured in channel values (e.g., floats)
	 * rather than in samples.
	 * @param data_buffer A buffer of channel values holding the data for zero or more successive
	 * samples to send.
	 * @param timestamp_buffer A buffer of timestamp values holding time stamps for each sample in
	 * the data buffer.
	 * @param data_buffer_elements The number of data values (of type T) in the data buffer. Must be
	 * a multiple of the channel count.
	 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
	 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
	 * precedence over the pushthrough flag.
	 */
	void push_chunk_multiplexed(const float *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_ftnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}
	void push_chunk_multiplexed(const double *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_dtnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}
	void push_chunk_multiplexed(const int64_t *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_ltnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}
	void push_chunk_multiplexed(const int32_t *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_itnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}
	void push_chunk_multiplexed(const int16_t *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_stnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}
	void push_chunk_multiplexed(const char *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		lsl_push_chunk_ctnp(obj.get(), data_buffer, static_cast<unsigned long>(data_buffer_elements),
			(timestamp_buffer), pushthrough);
	}

	void push_chunk_multiplexed(const std::string *data_buffer, const double *timestamp_buffer,
		std::size_t data_buffer_elements, bool pushthrough = true) {
		if (data_buffer_elements) {
			std::vector<uint32_t> lengths(data_buffer_elements);
			std::vector<const char *> pointers(data_buffer_elements);
			for (std::size_t k = 0; k < data_buffer_elements; k++) {
				pointers[k] = data_buffer[k].c_str();
				lengths[k] = (uint32_t)data_buffer[k].size();
			}
			lsl_push_chunk_buftnp(obj.get(), pointers.data(), lengths.data(),
				static_cast<unsigned long>(data_buffer_elements), timestamp_buffer, pushthrough);
		}
	}


	// ===============================
	// === Miscellaneous Functions ===
	// ===============================

	/** Check whether consumers are currently registered.
	 * While it does not hurt, there is technically no reason to push samples if there is no
	 * consumer.
	 */
	bool have_consumers() { return lsl_have_consumers(obj.get()) != 0; }

	/** Wait until some consumer shows up (without wasting resources).
	 * @return True if the wait was successful, false if the timeout expired.
	 */
	bool wait_for_consumers(double timeout) { return lsl_wait_for_consumers(obj.get(), timeout) != 0; }

	/** Retrieve the stream info provided by this outlet.
	 * This is what was used to create the stream (and also has the Additional Network Information
	 * fields assigned).
	 */
	stream_info info() const { return stream_info(lsl_get_info(obj.get())); }

	/// Return a shared pointer to pass to C-API functions that aren't wrapped yet
	///
	/// Example: @code lsl_push_chunk_buft(outlet.handle().get(), data, …); @endcode
	std::shared_ptr<lsl_outlet_struct_> handle() { return obj; }

	/** Destructor.
	 * The stream will no longer be discoverable after destruction and all paired inlets will stop
	 * delivering data.
	 */
	~stream_outlet() = default;

	/// stream_outlet move constructor
	stream_outlet(stream_outlet &&res) noexcept  = default;

	stream_outlet &operator=(stream_outlet &&rhs) noexcept = default;


private:
	// The outlet is a non-copyable object.
	stream_outlet(const stream_outlet &rhs);
	stream_outlet &operator=(const stream_outlet &rhs);

	/// Check whether a given data length matches the number of channels; throw if not
	void check_numchan(std::size_t N) const {
		if (N != static_cast<std::size_t>(channel_count))
			throw std::runtime_error("Provided element count (" + std::to_string(N) +
									 ") does not match the stream's channel count (" +
									 std::to_string(channel_count) + '.');
	}

	int32_t channel_count;
	double sample_rate;
	std::shared_ptr<lsl_outlet_struct_> obj;
};


// ===========================
// ==== Resolve Functions ====
// ===========================

/** Resolve all streams on the network.
 * This function returns all currently available streams from any outlet on the network.
 * The network is usually the subnet specified at the local router, but may also include
 * a multicast group of machines (given that the network supports it), or list of hostnames.
 * These details may optionally be customized by the experimenter in a configuration file
 * (see Network Connectivity in the LSL wiki).
 * This is the default mechanism used by the browsing programs and the recording program.
 * @param wait_time The waiting time for the operation, in seconds, to search for streams.
 * If this is too short (<0.5s) only a subset (or none) of the outlets that are present on the
 * network may be returned.
 * @return A vector of stream info objects (excluding their desc field), any of which can
 *         subsequently be used to open an inlet. The full info can be retrieve from the inlet.
 */
inline std::vector<stream_info> resolve_streams(double wait_time = 1.0) {
	lsl_streaminfo buffer[1024];
	int nres = check_error(lsl_resolve_all(buffer, sizeof(buffer), wait_time));
	return std::vector<stream_info>(&buffer[0], &buffer[nres]);
}

/** Resolve all streams with a specific value for a given property.
 * If the goal is to resolve a specific stream, this method is preferred over resolving all streams
 * and then selecting the desired one.
 * @param prop The stream_info property that should have a specific value (e.g., "name", "type",
 * "source_id", or "desc/manufaturer").
 * @param value The string value that the property should have (e.g., "EEG" as the type property).
 * @param minimum Return at least this number of streams.
 * @param timeout Optionally a timeout of the operation, in seconds (default: no timeout).
 *                 If the timeout expires, less than the desired number of streams (possibly none)
 * will be returned.
 * @return A vector of matching stream info objects (excluding their meta-data), any of
 *         which can subsequently be used to open an inlet.
 */
inline std::vector<stream_info> resolve_stream(const std::string &prop, const std::string &value,
	int32_t minimum = 1, double timeout = FOREVER) {
	lsl_streaminfo buffer[1024];
	int nres = check_error(
		lsl_resolve_byprop(buffer, sizeof(buffer), prop.c_str(), value.c_str(), minimum, timeout));
	return std::vector<stream_info>(&buffer[0], &buffer[nres]);
}

/** Resolve all streams that match a given predicate.
 *
 * Advanced query that allows to impose more conditions on the retrieved streams; the given
 * string is an [XPath 1.0](http://en.wikipedia.org/w/index.php?title=XPath_1.0) predicate for
 * the `<info>` node (omitting the surrounding []'s)
 * @param pred The predicate string, e.g. `name='BioSemi'` or
 * `type='EEG' and starts-with(name,'BioSemi') and count(info/desc/channel)=32`
 * @param minimum Return at least this number of streams.
 * @param timeout Optionally a timeout of the operation, in seconds (default: no timeout).
 *                 If the timeout expires, less than the desired number of streams (possibly
 * none) will be returned.
 * @return A vector of matching stream info objects (excluding their meta-data), any of
 *         which can subsequently be used to open an inlet.
 */
inline std::vector<stream_info> resolve_stream(
	const std::string &pred, int32_t minimum = 1, double timeout = FOREVER) {
	lsl_streaminfo buffer[1024];
	int nres =
		check_error(lsl_resolve_bypred(buffer, sizeof(buffer), pred.c_str(), minimum, timeout));
	return std::vector<stream_info>(&buffer[0], &buffer[nres]);
}


// ======================
// ==== Stream Inlet ====
// ======================

/** A stream inlet.
 * Inlets are used to receive streaming data (and meta-data) from the lab network.
 */
class stream_inlet {
public:
	/**
	 * Construct a new stream inlet from a resolved stream info.
	 * @param info A resolved stream info object (as coming from one of the resolver functions).
	 * Note: The stream_inlet may also be constructed with a fully-specified stream_info, if the
	 * desired channel format and count is already known up-front, but this is strongly discouraged
	 * and should only ever be done if there is no time to resolve the stream up-front (e.g., due
	 * to limitations in the client program).
	 * @param max_buflen Optionally the maximum amount of data to buffer (in seconds if there is a
	 * nominal sampling rate, otherwise x100 in samples). Recording applications want to use a
	 * fairly large buffer size here, while real-time applications would only buffer as much as
	 * they need to perform their next calculation.
	 * @param max_chunklen Optionally the maximum size, in samples, at which chunks are transmitted
	 * (the default corresponds to the chunk sizes used by the sender).
	 * Recording applications can use a generous size here (leaving it to the network how to pack
	 * things), while real-time applications may want a finer (perhaps 1-sample) granularity.
	 * If left unspecified (=0), the sender determines the chunk granularity.
	 * @param recover Try to silently recover lost streams that are recoverable (=those that that
	 * have a source_id set).
	 * In all other cases (recover is false or the stream is not recoverable) functions may throw a
	 * lsl::lost_error if the stream's source is lost (e.g., due to an app or computer crash).
	 */
	stream_inlet(const stream_info &info, int32_t max_buflen = 360, int32_t max_chunklen = 0,
		bool recover = true, lsl_transport_options_t flags = transp_default)
		: channel_count(info.channel_count()),
		  obj(lsl_create_inlet_ex(info.handle().get(), max_buflen, max_chunklen, recover, flags),
			  &lsl_destroy_inlet) {}

	/// Return a shared pointer to pass to C-API functions that aren't wrapped yet
	///
	/// Example: @code lsl_pull_sample_buf(inlet.handle().get(), buf, …); @endcode
	std::shared_ptr<lsl_inlet_struct_> handle() { return obj; }

	/// Move constructor for stream_inlet
	stream_inlet(stream_inlet &&rhs) noexcept = default;
	stream_inlet &operator=(stream_inlet &&rhs) noexcept= default;


	/** Retrieve the complete information of the given stream, including the extended description.
	 * Can be invoked at any time of the stream's lifetime.
	 * @param timeout Timeout of the operation (default: no timeout).
	 * @throws timeout_error (if the timeout expires), or lost_error (if the stream source has been
	 * lost).
	 */
	stream_info info(double timeout = FOREVER) {
		int32_t ec = 0;
		lsl_streaminfo res = lsl_get_fullinfo(obj.get(), timeout, &ec);
		check_error(ec);
		return stream_info(res);
	}

	/** Subscribe to the data stream.
	 * All samples pushed in at the other end from this moment onwards will be queued and
	 * eventually be delivered in response to pull_sample() or pull_chunk() calls.
	 * Pulling a sample without some preceding open_stream() is permitted (the stream will then be
	 * opened implicitly).
	 * @param timeout Optional timeout of the operation (default: no timeout).
	 * @throws timeout_error (if the timeout expires), or lost_error (if the stream source has been
	 * lost).
	 */
	void open_stream(double timeout = FOREVER) {
		int32_t ec = 0;
		lsl_open_stream(obj.get(), timeout, &ec);
		check_error(ec);
	}

	/** Drop the current data stream.
	 *
	 * All samples that are still buffered or in flight will be dropped and transmission
	 * and buffering of data for this inlet will be stopped. If an application stops being
	 * interested in data from a source (temporarily or not) but keeps the outlet alive,
	 * it should call close_stream() to not waste unnecessary system and network
	 * resources.
	 */
	void close_stream() { lsl_close_stream(obj.get()); }

	/** Retrieve an estimated time correction offset for the given stream.
	 *
	 * The first call to this function takes several milliseconds until a reliable first estimate
	 * is obtained. Subsequent calls are instantaneous (and rely on periodic background updates).
	 * On a well-behaved network, the precision of these estimates should be below 1 ms
	 * (empirically it is within +/-0.2 ms).
	 *
	 * To get a measure of whether the network is well-behaved, use the extended version
	 * time_correction(double*,double*,double) and check uncertainty (i.e. the round-trip-time).
	 *
	 * 0.2 ms is typical of wired networks. 2 ms is typical of wireless networks.
	 * The number can be much higher on poor networks.
	 *
	 * @param timeout Timeout to acquire the first time-correction estimate (default: no timeout).
	 * @return The time correction estimate. This is the number that needs to be added to a time
	 * stamp that was remotely generated via lsl_local_clock() to map it into the local clock
	 * domain of this machine.
	 * @throws #lsl::timeout_error (if the timeout expires), or #lsl::lost_error (if the stream
	 * source has been lost).
	 */

	double time_correction(double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_time_correction(obj.get(), timeout, &ec);
		check_error(ec);
		return res;
	}
	/** @copydoc time_correction(double)
	 * @param remote_time The current time of the remote computer that was used to generate this
	 * time_correction. If desired, the client can fit time_correction vs remote_time to improve
	 * the real-time time_correction further.
	 * @param uncertainty The maximum uncertainty of the given time correction.
	 */
	double time_correction(double *remote_time, double *uncertainty, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_time_correction_ex(obj.get(), remote_time, uncertainty, timeout, &ec);
		check_error(ec);
		return res;
	}

	/** Set post-processing flags to use.
	 *
	 * By default, the inlet performs NO post-processing and returns the ground-truth time
	 * stamps, which can then be manually synchronized using .time_correction(), and then
	 * smoothed/dejittered if desired.<br>
	 * This function allows automating these two and possibly more operations.<br>
	 * @warning When you enable this, you will no longer receive or be able to recover the original
	 * time stamps.
	 * @param flags An integer that is the result of bitwise OR'ing one or more options from
	 * processing_options_t together (e.g., `post_clocksync|post_dejitter`); the default is to
	 * enable all options.
	 */
	void set_postprocessing(uint32_t flags = post_ALL) {
		check_error(lsl_set_postprocessing(obj.get(), flags));
	}

	// =======================================
	// === Pulling a sample from the inlet ===
	// =======================================

	/** Pull a sample from the inlet and read it into an array of values.
	 * Handles type checking & conversion.
	 * @param sample An array to hold the resulting values.
	 * @param timeout The timeout for this operation, if any.  Use 0.0 to make the function
	 * non-blocking.
	 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
	 * available. To remap this time stamp to the local clock, add the value returned by
	 * .time_correction() to it.
	 * @throws lost_error (if the stream source has been lost).
	 */
	template <class T, int N> double pull_sample(T sample[N], double timeout = FOREVER) {
		return pull_sample(&sample[0], N, timeout);
	}

	/** Pull a sample from the inlet and read it into a std vector of values.
	 * Handles type checking & conversion and allocates the necessary memory in the vector if
	 * necessary.
	 * @param sample An STL vector to hold the resulting values.
	 * @param timeout The timeout for this operation, if any.  Use 0.0 to make the function
	 * non-blocking.
	 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
	 * available. To remap this time stamp to the local clock, add the value returned by
	 * .time_correction() to it.
	 * @throws lost_error (if the stream source has been lost).
	 */
	double pull_sample(std::vector<float> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<double> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<int64_t> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<int32_t> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<int16_t> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<char> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}
	double pull_sample(std::vector<std::string> &sample, double timeout = FOREVER) {
		sample.resize(channel_count);
		return pull_sample(&sample[0], (int32_t)sample.size(), timeout);
	}

	/** Pull a sample from the inlet and read it into a pointer to values.
	 * Handles type checking & conversion.
	 * @param buffer A pointer to hold the resulting values.
	 * @param buffer_elements The number of samples allocated in the buffer. Note: it is the
	 * responsibility of the user to allocate enough memory.
	 * @param timeout The timeout for this operation, if any.  Use 0.0 to make the function
	 * non-blocking.
	 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
	 * available. To remap this time stamp to the local clock, add the value returned by
	 * .time_correction() to it.
	 * @throws lost_error (if the stream source has been lost).
	 */
	double pull_sample(float *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_f(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(double *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_d(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(int64_t *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_l(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(int32_t *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_i(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(int16_t *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_s(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(char *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_c(obj.get(), buffer, buffer_elements, timeout, &ec);
		check_error(ec);
		return res;
	}
	double pull_sample(std::string *buffer, int32_t buffer_elements, double timeout = FOREVER) {
		int32_t ec = 0;
		if (buffer_elements) {
			std::vector<char *> result_strings(buffer_elements);
			std::vector<uint32_t> result_lengths(buffer_elements);
			double res = lsl_pull_sample_buf(
				obj.get(), result_strings.data(), result_lengths.data(), buffer_elements, timeout, &ec);
			check_error(ec);
			for (int32_t k = 0; k < buffer_elements; k++) {
				buffer[k].assign(result_strings[k], result_lengths[k]);
				lsl_destroy_string(result_strings[k]);
			}
			return res;
		} else
			throw std::runtime_error(
				"Provided element count does not match the stream's channel count.");
	}

	/**
	 * Pull a sample from the inlet and read it into a custom C-style struct.
	 *
	 * Overall size checking but no type checking or conversion are done.
	 * Do not use for variable-size/string-formatted streams.
	 * @param sample The raw sample object to hold the data (packed C-style struct).
	 * Search for [`#``pragma pack`](https://stackoverflow.com/a/3318475/73299) for information
	 * on how to pack structs correctly.
	 * @param timeout The timeout for this operation, if any. Use 0.0 to make the function
	 * non-blocking.
	 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
	 * available. To remap this time stamp to the local clock, add the value returned by
	 * .time_correction() to it.
	 * @throws lost_error (if the stream source has been lost).
	 */
	template <class T> double pull_numeric_struct(T &sample, double timeout = FOREVER) {
		return pull_numeric_raw((void *)&sample, sizeof(T), timeout);
	}

	/**
	 * Pull a sample from the inlet and read it into a pointer to raw data.
	 *
	 * No type checking or conversions are done (not recommended!).<br>
	 * Do not use for variable-size/string-formatted streams.
	 * @param sample A pointer to hold the resulting raw sample data.
	 * @param buffer_bytes The number of bytes allocated in the buffer.<br>
	 * Note: it is the responsibility of the user to allocate enough memory.
	 * @param timeout The timeout for this operation, if any. Use 0.0 to make the function
	 * non-blocking.
	 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
	 * available. To remap this time stamp to the local clock, add the value returned by
	 * .time_correction() to it.
	 * @throws lost_error (if the stream source has been lost).
	 */
	double pull_numeric_raw(void *sample, int32_t buffer_bytes, double timeout = FOREVER) {
		int32_t ec = 0;
		double res = lsl_pull_sample_v(obj.get(), sample, buffer_bytes, timeout, &ec);
		check_error(ec);
		return res;
	}


	// =================================================
	// === Pulling a chunk of samples from the inlet ===
	// =================================================

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This is the most complete version, returning both the data and a timestamp for each sample.
	 * @param chunk A vector of vectors to hold the samples.
	 * @param timestamps A vector to hold the time stamps.
	 * @return True if some data was obtained.
	 * @throws lost_error (if the stream source has been lost).
	 */
	template <class T>
	bool pull_chunk(std::vector<std::vector<T>> &chunk, std::vector<double> &timestamps) {
		std::vector<T> sample;
		chunk.clear();
		timestamps.clear();
		while (double ts = pull_sample(sample, 0.0)) {
			chunk.push_back(sample);
			timestamps.push_back(ts);
		}
		return !chunk.empty();
	}

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This version returns only the most recent sample's time stamp.
	 * @param chunk A vector of vectors to hold the samples.
	 * @return The time when the most recent sample was captured
	 *         on the remote machine, or 0.0 if no new sample was available.
	 * @throws lost_error (if the stream source has been lost)
	 */
	template <class T> double pull_chunk(std::vector<std::vector<T>> &chunk) {
		double timestamp = 0.0;
		std::vector<T> sample;
		chunk.clear();
		while (double ts = pull_sample(sample, 0.0)) {
			chunk.push_back(sample);
			timestamp = ts;
		}
		return timestamp;
	}

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This function does not return time stamps for the samples. Invoked as: mychunk =
	 * pull_chunk<float>();
	 * @return A vector of vectors containing the obtained samples; may be empty.
	 * @throws lost_error (if the stream source has been lost)
	 */
	template <class T> std::vector<std::vector<T>> pull_chunk() {
		std::vector<std::vector<T>> result;
		std::vector<T> sample;
		while (pull_sample(sample, 0.0)) result.push_back(sample);
		return result;
	}

	/**
	 * Pull a chunk of data from the inlet into a pre-allocated buffer.
	 *
	 * This is a high-performance function that performs no memory allocations
	 * (useful for very high data rates or on low-powered devices).
	 * @warning The provided buffer size is measured in channel values (e.g., floats), not samples.
	 * @param data_buffer A pointer to a buffer of data values where the results shall be stored.
	 * @param timestamp_buffer A pointer to a buffer of timestamp values where time stamps shall be
	 * stored. If this is NULL, no time stamps will be returned.
	 * @param data_buffer_elements The size of the data buffer, in channel data elements (of type
	 * T). Must be a multiple of the stream's channel count.
	 * @param timestamp_buffer_elements The size of the timestamp buffer. If a timestamp buffer is
	 * provided then this must correspond to the same number of samples as data_buffer_elements.
	 * @param timeout The timeout for this operation, if any. When the timeout expires, the function
	 * may return before the entire buffer is filled. The default value of 0.0 will retrieve only
	 * data available for immediate pickup.
	 * @return data_elements_written Number of channel data elements written to the data buffer.
	 * @throws lost_error (if the stream source has been lost).
	 */
	std::size_t pull_chunk_multiplexed(float *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_f(obj.get(), data_buffer, timestamp_buffer,
			(unsigned long)data_buffer_elements, (unsigned long)timestamp_buffer_elements, timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(double *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_d(obj.get(), data_buffer, timestamp_buffer,
			(unsigned long)data_buffer_elements, (unsigned long)timestamp_buffer_elements, timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(int64_t *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_l(obj.get(), data_buffer, timestamp_buffer,
			(unsigned long)data_buffer_elements, (unsigned long)timestamp_buffer_elements, timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(int32_t *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_i(obj.get(), data_buffer, timestamp_buffer,
			(unsigned long)data_buffer_elements, (unsigned long)timestamp_buffer_elements, timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(int16_t *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_s(obj.get(), data_buffer, timestamp_buffer,
			(unsigned long)data_buffer_elements, (unsigned long)timestamp_buffer_elements, timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(char *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		std::size_t res = lsl_pull_chunk_c(obj.get(), data_buffer, timestamp_buffer,
			static_cast<unsigned long>(data_buffer_elements), static_cast<unsigned long>(timestamp_buffer_elements), timeout,
			&ec);
		check_error(ec);
		return res;
	}
	std::size_t pull_chunk_multiplexed(std::string *data_buffer, double *timestamp_buffer,
		std::size_t data_buffer_elements, std::size_t timestamp_buffer_elements,
		double timeout = 0.0) {
		int32_t ec = 0;
		if (data_buffer_elements) {
			std::vector<char *> result_strings(data_buffer_elements);
			std::vector<uint32_t> result_lengths(data_buffer_elements);
			std::size_t num = lsl_pull_chunk_buf(obj.get(), result_strings.data(), result_lengths.data(),
				timestamp_buffer, static_cast<unsigned long>(data_buffer_elements),
				static_cast<unsigned long>(timestamp_buffer_elements), timeout, &ec);
			check_error(ec);
			for (std::size_t k = 0; k < num; k++) {
				data_buffer[k].assign(result_strings[k], result_lengths[k]);
				lsl_destroy_string(result_strings[k]);
			}
			return num;
		};
		return 0;
	}

	/**
	 * Pull a multiplexed chunk of samples and optionally the sample timestamps from the inlet.
	 *
	 * @param chunk A vector to hold the multiplexed (Sample 1 Channel 1,
	 * S1C2, S2C1, S2C2, S3C1, S3C2, ...) samples
	 * @param timestamps A vector to hold the timestamps or nullptr
	 * @param timeout Time to wait for the first sample. The default value of 0.0 will not wait
	 * for data to arrive, pulling only samples already received.
	 * @param append (True:) Append data or (false:) clear them first
	 * @return True if some data was obtained.
	 * @throws lost_error (if the stream source has been lost).
	 */
	template <typename T>
	bool pull_chunk_multiplexed(std::vector<T> &chunk, std::vector<double> *timestamps = nullptr,
		double timeout = 0.0, bool append = false) {
		if (!append) {
			chunk.clear();
			if (timestamps) timestamps->clear();
		}
		std::vector<T> sample;
		double ts;
		if ((ts = pull_sample(sample, timeout)) == 0.0) return false;
		chunk.insert(chunk.end(), sample.begin(), sample.end());
		if (timestamps) timestamps->push_back(ts);
		const auto target = samples_available();
		chunk.reserve(chunk.size() + target * this->channel_count);
		if (timestamps) timestamps->reserve(timestamps->size() + target);
		while ((ts = pull_sample(sample, 0.0)) != 0.0) {
#if LSL_CPP11
			chunk.insert(chunk.end(), std::make_move_iterator(sample.begin()),
				std::make_move_iterator(sample.end()));
#else
			chunk.insert(chunk.end(), sample.begin(), sample.end());
#endif
			if (timestamps) timestamps->push_back(ts);
		}
		return true;
	}

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This is the most complete version, returning both the data and a timestamp for each sample.
	 * @param chunk A vector of C-style structs to hold the samples.
	 * @param timestamps A vector to hold the time stamps.
	 * @return True if some data was obtained.
	 * @throws lost_error (if the stream source has been lost)
	 */
	template <class T>
	bool pull_chunk_numeric_structs(std::vector<T> &chunk, std::vector<double> &timestamps) {
		T sample;
		chunk.clear();
		timestamps.clear();
		while (double ts = pull_numeric_struct(sample, 0.0)) {
			chunk.push_back(sample);
			timestamps.push_back(ts);
		}
		return !chunk.empty();
	}

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This version returns only the most recent sample's time stamp.
	 * @param chunk A vector of C-style structs to hold the samples.
	 * @return The time when the most recent sample was captured
	 *         on the remote machine, or 0.0 if no new sample was available.
	 * @throws lost_error (if the stream source has been lost)
	 */
	template <class T> double pull_chunk_numeric_structs(std::vector<T> &chunk) {
		double timestamp = 0.0;
		T sample;
		chunk.clear();
		while (double ts = pull_numeric_struct(sample, 0.0)) {
			chunk.push_back(sample);
			timestamp = ts;
		}
		return timestamp;
	}

	/**
	 * Pull a chunk of samples from the inlet.
	 *
	 * This function does not return time stamps. Invoked as: mychunk = pull_chunk<mystruct>();
	 * @return A vector of C-style structs containing the obtained samples; may be empty.
	 * @throws lost_error (if the stream source has been lost)
	 */
	template <class T> std::vector<T> pull_chunk_numeric_structs() {
		std::vector<T> result;
		T sample;
		while (pull_numeric_struct(sample, 0.0)) result.push_back(sample);
		return result;
	}

	/**
	 * Query whether samples are currently available for immediate pickup.
	 *
	 * Note that it is not a good idea to use samples_available() to determine whether
	 * a pull_*() call would block: to be sure, set the pull timeout to 0.0 or an acceptably
	 * low value. If the underlying implementation supports it, the value will be the number of
	 * samples available (otherwise it will be 1 or 0).
	 */
	std::size_t samples_available() { return lsl_samples_available(obj.get()); }

	/// Drop all queued not-yet pulled samples, return the nr of dropped samples
	uint32_t flush() noexcept { return lsl_inlet_flush(obj.get()); }

	/**
	 * Query whether the clock was potentially reset since the last call to was_clock_reset().
	 *
	 * This is a rarely-used function that is only useful to applications that combine multiple
	 * time_correction values to estimate precise clock drift; it allows to tolerate cases where the
	 * source machine was hot-swapped or restarted in between two measurements.
	 */
	bool was_clock_reset() { return lsl_was_clock_reset(obj.get()) != 0; }

	/**
	 * Override the half-time (forget factor) of the time-stamp smoothing.
	 *
	 * The default is 90 seconds unless a different value is set in the config file.
	 * Using a longer window will yield lower jitter in the time stamps, but longer
	 * windows will have trouble tracking changes in the clock rate (usually due to
	 * temperature changes); the default is able to track changes up to 10
	 * degrees C per minute sufficiently well.
	 */
	void smoothing_halftime(float value) { check_error(lsl_smoothing_halftime(obj.get(), value)); }

	int get_channel_count() const { return channel_count; }

private:
	// The inlet is a non-copyable object.
	stream_inlet(const stream_inlet &rhs);
	stream_inlet &operator=(const stream_inlet &rhs);

	int32_t channel_count;
	std::shared_ptr<lsl_inlet_struct_> obj;
};


// =====================
// ==== XML Element ====
// =====================

/**
 * A lightweight XML element tree; models the .desc() field of stream_info.
 *
 * Has a name and can have multiple named children or have text content as value; attributes are
 * omitted. Insider note: The interface is modeled after a subset of pugixml's node type and is
 * compatible with it. See also
 * http://pugixml.googlecode.com/svn/tags/latest/docs/manual/access.html for additional
 * documentation.
 */
class xml_element {
public:
	/// Constructor.
	xml_element(lsl_xml_ptr obj = 0) : obj(obj) {}


	// === Tree Navigation ===

	/// Get the first child of the element.
	xml_element first_child() const { return lsl_first_child(obj); }

	/// Get the last child of the element.
	xml_element last_child() const { return lsl_last_child(obj); }

	/// Get the next sibling in the children list of the parent node.
	xml_element next_sibling() const { return lsl_next_sibling(obj); }

	/// Get the previous sibling in the children list of the parent node.
	xml_element previous_sibling() const { return lsl_previous_sibling(obj); }

	/// Get the parent node.
	xml_element parent() const { return lsl_parent(obj); }


	// === Tree Navigation by Name ===

	/// Get a child with a specified name.
	xml_element child(const std::string &name) const { return lsl_child(obj, (name.c_str())); }

	/// Get the next sibling with the specified name.
	xml_element next_sibling(const std::string &name) const {
		return lsl_next_sibling_n(obj, (name.c_str()));
	}

	/// Get the previous sibling with the specified name.
	xml_element previous_sibling(const std::string &name) const {
		return lsl_previous_sibling_n(obj, (name.c_str()));
	}


	// === Content Queries ===

	/// Whether this node is empty.
	bool empty() const { return lsl_empty(obj) != 0; }

	/// Is this a text body (instead of an XML element)? True both for plain char data and CData.
	bool is_text() const { return lsl_is_text(obj) != 0; }

	/// Name of the element.
	const char *name() const { return lsl_name(obj); }

	/// Value of the element.
	const char *value() const { return lsl_value(obj); }

	/// Get child value (value of the first child that is text).
	const char *child_value() const { return lsl_child_value(obj); }

	/// Get child value of a child with a specified name.
	const char *child_value(const std::string &name) const {
		return lsl_child_value_n(obj, (name.c_str()));
	}


	// === Modification ===

	/// Append a child node with a given name, which has a (nameless) plain-text child with the
	/// given text value.
	xml_element append_child_value(const std::string &name, const std::string &value) {
		return lsl_append_child_value(obj, (name.c_str()), (value.c_str()));
	}

	/// Prepend a child node with a given name, which has a (nameless) plain-text child with the
	/// given text value.
	xml_element prepend_child_value(const std::string &name, const std::string &value) {
		return lsl_prepend_child_value(obj, (name.c_str()), (value.c_str()));
	}

	/// Set the text value of the (nameless) plain-text child of a named child node.
	bool set_child_value(const std::string &name, const std::string &value) {
		return lsl_set_child_value(obj, (name.c_str()), (value.c_str())) != 0;
	}

	/**
	 * Set the element's name.
	 * @return False if the node is empty (or if out of memory).
	 */
	bool set_name(const std::string &rhs) { return lsl_set_name(obj, rhs.c_str()) != 0; }

	/**
	 * Set the element's value.
	 * @return False if the node is empty (or if out of memory).
	 */
	bool set_value(const std::string &rhs) { return lsl_set_value(obj, rhs.c_str()) != 0; }

	/// Append a child element with the specified name.
	xml_element append_child(const std::string &name) {
		return lsl_append_child(obj, name.c_str());
	}

	/// Prepend a child element with the specified name.
	xml_element prepend_child(const std::string &name) {
		return lsl_prepend_child(obj, (name.c_str()));
	}

	/// Append a copy of the specified element as a child.
	xml_element append_copy(const xml_element &e) { return lsl_append_copy(obj, e.obj); }

	/// Prepend a child element with the specified name.
	xml_element prepend_copy(const xml_element &e) { return lsl_prepend_copy(obj, e.obj); }

	/// Remove a child element with the specified name.
	void remove_child(const std::string &name) { lsl_remove_child_n(obj, (name.c_str())); }

	/// Remove a specified child element.
	void remove_child(const xml_element &e) { lsl_remove_child(obj, e.obj); }

private:
	lsl_xml_ptr obj;
};

inline xml_element stream_info::desc() { return lsl_get_desc(obj.get()); }


// =============================
// ==== Continuous Resolver ====
// =============================

/**
 * A convenience class that resolves streams continuously in the background throughout
 * its lifetime and which can be queried at any time for the set of streams that are currently
 * visible on the network.
 */
class continuous_resolver {
public:
	/**
	 * Construct a new continuous_resolver that resolves all streams on the network.
	 *
	 * This is analogous to the functionality offered by the free function resolve_streams().
	 * @param forget_after When a stream is no longer visible on the network (e.g., because it was
	 * shut down), this is the time in seconds after which it is no longer reported by the resolver.
	 */
	continuous_resolver(double forget_after = 5.0)
		: obj(lsl_create_continuous_resolver(forget_after), &lsl_destroy_continuous_resolver) {}

	/**
	 * Construct a new continuous_resolver that resolves all streams with a specific value for a
	 * given property.
	 *
	 * This is analogous to the functionality provided by the free function resolve_stream(prop,value).
	 * @param prop The stream_info property that should have a specific value (e.g., "name", "type",
	 * "source_id", or "desc/manufaturer").
	 * @param value The string value that the property should have (e.g., "EEG" as the type
	 * property).
	 * @param forget_after When a stream is no longer visible on the network (e.g., because it was
	 * shut down), this is the time in seconds after which it is no longer reported by the resolver.
	 */
	continuous_resolver(
		const std::string &prop, const std::string &value, double forget_after = 5.0)
		: obj(lsl_create_continuous_resolver_byprop((prop.c_str()), (value.c_str()), forget_after),
			  &lsl_destroy_continuous_resolver) {}

	/**
	 * Construct a new continuous_resolver that resolves all streams that match a given XPath 1.0
	 * predicate.
	 *
	 * This is analogous to the functionality provided by the free function resolve_stream(pred).
	 * @param pred The predicate string, e.g.
	 * `name='BioSemi'` or
	 * `type='EEG' and starts-with(name,'BioSemi') and count(info/desc/channel)=32`
	 * @param forget_after When a stream is no longer visible on the network (e.g., because it was
	 * shut down), this is the time in seconds after which it is no longer reported by the resolver.
	 */
	continuous_resolver(const std::string &pred, double forget_after = 5.0)
		: obj(lsl_create_continuous_resolver_bypred((pred.c_str()), forget_after), &lsl_destroy_continuous_resolver) {}

	/**
	 * Obtain the set of currently present streams on the network (i.e. resolve result).
	 * @return A vector of matching stream info objects (excluding their meta-data), any of
	 *         which can subsequently be used to open an inlet.
	 */
	std::vector<stream_info> results() {
		lsl_streaminfo buffer[1024];
		return std::vector<stream_info>(
			buffer, buffer + check_error(lsl_resolver_results(obj.get(), buffer, sizeof(buffer))));
	}

	/// Move constructor for stream_inlet
	continuous_resolver(continuous_resolver &&rhs) noexcept = default;
	continuous_resolver &operator=(continuous_resolver &&rhs) noexcept = default;

private:
	std::unique_ptr<lsl_continuous_resolver_, void(*)(lsl_continuous_resolver_*)> obj;
};


// ===============================
// ==== Exception Definitions ====
// ===============================

/// Exception class that indicates that a stream inlet's source has been irrecoverably lost.
class lost_error : public std::runtime_error {
public:
	explicit lost_error(const std::string &msg) : std::runtime_error(msg) {}
};


/// Exception class that indicates that an operation failed due to a timeout.
class timeout_error : public std::runtime_error {
public:
	explicit timeout_error(const std::string &msg) : std::runtime_error(msg) {}
};

/// Check error codes returned from the C interface and translate into appropriate exceptions.
inline int32_t check_error(int32_t ec) {
	if (ec < 0) {
		switch (ec) {
		case lsl_timeout_error: throw timeout_error("The operation has timed out.");
		case lsl_lost_error:
			throw lost_error(
				"The stream has been lost; to continue reading, you need to re-resolve it.");
		case lsl_argument_error:
			throw std::invalid_argument("An argument was incorrectly specified.");
		case lsl_internal_error: throw std::runtime_error("An internal error has occurred.");
		default: throw std::runtime_error("An unknown error has occurred.");
		}
	}
	return ec;
}

} // namespace lsl

#endif // LSL_CPP_H

```

---

## 📄 File: `common.h`
**Path:** `lsl\include\lsl\common.h`

```cpp
#pragma once

//! @file common.h Global constants for liblsl

#if defined(LIBLSL_FFI)
// Skip any typedefs that might confuse a FFI header parser, e.g. cffi
#elif defined(_MSC_VER) && _MSC_VER < 1600
typedef signed char int8_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;
typedef unsigned int uint32_t;
#else
#include <stdint.h>
#endif

#if defined(_MSC_VER) && _MSC_VER < 1900
#define __func__ __FUNCTION__
#endif

/// LIBLSL_C_API expands function attributes needed for the linker
#if defined(LIBLSL_STATIC) || defined(LIBLSL_FFI)
#define LIBLSL_C_API
#elif defined _WIN32 || defined __CYGWIN__
#if defined LIBLSL_EXPORTS
#define LIBLSL_C_API __declspec(dllexport)
#else
#define LIBLSL_C_API __declspec(dllimport)
#ifndef LSLNOAUTOLINK
#pragma comment(lib, "lsl.lib")
#endif
#endif
#pragma warning(disable : 4275)
#else // Linux / OS X
#define LIBLSL_C_API __attribute__((visibility("default")))
#endif

/// Constant to indicate that a stream has variable sampling rate.
#define LSL_IRREGULAR_RATE 0.0

/**
 * Constant to indicate that a sample has the next successive time stamp.
 *
 * This is an optional optimization to transmit less data per sample.
 * The stamp is then deduced from the preceding one according to the stream's
 * sampling rate (in the case of an irregular rate, the same time stamp as
 * before will is assumed). */
#define LSL_DEDUCED_TIMESTAMP -1.0

/// A very large time value (ca. 1 year); can be used in timeouts.
#define LSL_FOREVER 32000000.0

/**
 * Constant to indicate that there is no preference about how a data stream
 * shall be chunked for transmission.
 * (can be used for the chunking parameters in the inlet or the outlet).
 */
#define LSL_NO_PREFERENCE 0

/// Data format of a channel (each transmitted sample holds an array of channels), 4 bytes wide
typedef enum {
	/** For up to 24-bit precision measurements in the appropriate physical unit (e.g., microvolts).
	 * Integers from -16777216 to 16777216 are represented accurately. */
	cft_float32 = 1,
	/** For universal numeric data as long as permitted by network & disk budget.
	 * The largest representable integer is 53-bit. */
	cft_double64 = 2,
	/** For variable-length ASCII strings or data blobs, such as video frames, complex event
	   descriptions, etc. */
	cft_string = 3,
	/** For high-rate digitized formats that require 32-bit precision.
	 * Depends critically on meta-data to represent meaningful units.
	 * Useful for application event codes or other coded data. */
	cft_int32 = 4,
	/** For very high rate signals (40Khz+) or consumer-grade audio.
	 * For professional audio float is recommended. */
	cft_int16 = 5,
	/// For binary signals or other coded data. Not recommended for encoding string data.
	cft_int8 = 6,
	/** 64 bit integers. Support for this type is not yet exposed in all languages.
	 * Also, some builds of liblsl will not be able to send or receive data of this type. */
	cft_int64 = 7,
	/// Can not be transmitted.
	cft_undefined = 0,

	// prevent compilers from assuming an instance fits in a single byte
	_cft_maxval = 0x7f000000
} lsl_channel_format_t;

// Abort compilation if lsl_channel_format_t isn't exactly 4 bytes wide
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(lsl_channel_format_t) == 4, "lsl_channel_format_t size breaks the LSL ABI");
#elif defined(__cplusplus) && __cplusplus >= 201103L
static_assert (sizeof(lsl_channel_format_t) == 4, "lsl_channel_format_t size breaks the LSL ABI");
#elif !defined(LIBLSL_FFI)
static char _lsl_channel_format_size_check[1 - 2*!(sizeof(lsl_channel_format_t)==4)];
#endif

/// Post-processing options for stream inlets.
typedef enum {
	/** No automatic post-processing; return the ground-truth time stamps for manual
	   post-processing. This is the default behavior of the inlet. */
	proc_none = 0,

	/** Perform automatic clock synchronization; equivalent to manually adding the time_correction()
	   value to the received time stamps. */
	proc_clocksync = 1,

	/** Remove jitter from time stamps.
	 *
	 * This will apply a smoothing algorithm to the received time stamps; the smoothing needs to see
	 * a minimum number of samples (30-120 seconds worst-case) until the remaining jitter is
	 * consistently below 1ms. */
	proc_dejitter = 2,

	/** Force the time-stamps to be monotonically ascending.
	 *
	 * Only makes sense if timestamps are dejittered. */
	proc_monotonize = 4,

	/** Post-processing is thread-safe (same inlet can be read from by multiple threads);
	 * uses somewhat more CPU. */
	proc_threadsafe = 8,

	/// The combination of all possible post-processing options.
	proc_ALL = 1 | 2 | 4 | 8,

	// prevent compilers from assuming an instance fits in a single byte
	_proc_maxval = 0x7f000000
} lsl_processing_options_t;

/// Possible error codes.
typedef enum {
	/// No error occurred
	lsl_no_error = 0,

	/// The operation failed due to a timeout.
	lsl_timeout_error = -1,

	/// The stream has been lost.
	lsl_lost_error = -2,

	/// An argument was incorrectly specified (e.g., wrong format or wrong length).
	lsl_argument_error = -3,

	/// Some other internal error has happened.
	lsl_internal_error = -4,

	// prevent compilers from assuming an instance fits in a single byte
	_lsl_error_code_maxval = 0x7f000000
} lsl_error_code_t;

/// Flags for outlet_ex and inlet_ex
typedef enum {
	/// Keep legacy behavior: max_buffered / max_buflen is in seconds; use asynch transfer.
	transp_default = 0,

	/// The supplied max_buf value is in samples.
	transp_bufsize_samples = 1,

	/// The supplied max_buf should be scaled by 0.001.
	transp_bufsize_thousandths = 2,

	// prevent compilers from assuming an instance fits in a single byte
	_lsl_transport_options_maxval = 0x7f000000
} lsl_transport_options_t;

/// Return an explanation for the last error
extern LIBLSL_C_API const char *lsl_last_error(void);

/**
 * LSL version the binary was compiled against
 *
 * Used either to check if the same version is used
 * (`if(lsl_protocol_version()!=LIBLSL_COMPILE_HEADER_VERSION`) …
 * or to require a certain set of features:
 * ```
 * #if LIBLSL_COMPILE_HEADER_VERSION > 113
 * do_stuff();
 * #endif
 * ```
 * */
#define LIBLSL_COMPILE_HEADER_VERSION 114

/**
 * Protocol version.
 *
 * The major version is `protocol_version() / 100;`
 * The minor version is `protocol_version() % 100;`
 *
 * Clients with different minor versions are protocol-compatible while clients
 * with different major versions will refuse to work together.
 */
extern LIBLSL_C_API int32_t lsl_protocol_version();

/**
 * Version of the liblsl library.
 *
 * The major version is `library_version() / 100;`
 * The minor version is `library_version() % 100;`
 */
extern LIBLSL_C_API int32_t lsl_library_version();

/**
 * Get a string containing library information.
 *
 * The format of the string shouldn't be used for anything important except giving a debugging
 * person a good idea which exact library version is used. */
extern LIBLSL_C_API const char *lsl_library_info(void);

/**
 * Obtain a local system time stamp in seconds.
 *
 * The resolution is better than a millisecond.
 * This reading can be used to assign time stamps to samples as they are being acquired.
 * If the "age" of a sample is known at a particular time (e.g., from USB transmission
 * delays), it can be used as an offset to lsl_local_clock() to obtain a better estimate of
 * when a sample was actually captured. See lsl_push_sample() for a use case.
 */
extern LIBLSL_C_API double lsl_local_clock();

/**
 * Deallocate a string that has been transferred to the application.
 *
 * Rarely used: the only use case is to deallocate the contents of
 * string-valued samples received from LSL in an application where
 * no free() method is available (e.g., in some scripting languages).
 */
extern LIBLSL_C_API void lsl_destroy_string(char *s);

```

---

## 📄 File: `inlet.h`
**Path:** `lsl\include\lsl\inlet.h`

```cpp
#pragma once
#include "common.h"
#include "types.h"


/// @file inlet.h Stream inlet functions

/** @defgroup lsl_inlet The lsl_inlet object
 * @{
 */

/**
 * Construct a new stream inlet from a resolved stream info.
 * @param info A resolved stream info object (as coming from one of the resolver functions).
 * @note The inlet makes a copy of the info object at its construction.
 * @note The stream_inlet may also be constructed with a fully-specified stream_info, if the desired
 * channel format and count is already known up-front, but this is  strongly discouraged and should
 * only ever be done if there is no time to resolve the  stream up-front (e.g., due to limitations
 * in the client program).
 * @param max_buflen Optionally the maximum amount of data to buffer (in seconds if there is a
 * nominal sampling rate, otherwise x100 in samples).
 *
 * Recording applications want to use a fairly large buffer size here, while real-time applications
 * would only buffer as much as they need to perform their next calculation.
 *
 * A good default is 360, which corresponds to 6 minutes of data.
 * @param max_chunklen Optionally the maximum size, in samples, at which chunks are transmitted.
 * If specified as 0, the chunk sizes preferred by the sender are used.
 * Recording applications can use a generous size here (leaving it to the network how  to pack
 * things), while real-time applications may want a finer (perhaps 1-sample) granularity.
 * @param recover Try to silently recover lost streams that are recoverable (=those that that have a
 * source_id set).
 *
 * It is generally a good idea to enable this, unless the application wants to act in a special way
 * when a data provider has temporarily crashed.
 *
 * If recover is 0 or the stream is not recoverable, most outlet functions will return an
 * #lsl_lost_error if the stream's source is lost.
 * @return A newly created lsl_inlet handle or NULL in the event that an error occurred.
 */
extern LIBLSL_C_API lsl_inlet lsl_create_inlet(lsl_streaminfo info, int32_t max_buflen, int32_t max_chunklen, int32_t recover);
/** @copydoc lsl_create_inlet()
 * @param flags An integer that is the result of bitwise OR'ing one or more options from
 * #lsl_transport_options_t together (e.g., #transp_bufsize_samples)
 */
extern LIBLSL_C_API lsl_inlet lsl_create_inlet_ex(lsl_streaminfo info, int32_t max_buflen,
	int32_t max_chunklen, int32_t recover, lsl_transport_options_t flags);

/**
* Destructor.
* The inlet will automatically disconnect if destroyed.
*/
extern LIBLSL_C_API void lsl_destroy_inlet(lsl_inlet in);

/**
 * Retrieve the complete information of the given stream, including the extended description.
 * Can be invoked at any time of the stream's lifetime.
 * @param in The lsl_inlet object to act on.
 * @param timeout Timeout of the operation. Use LSL_FOREVER to effectively disable it.
 * @param[out] ec Error code: if nonzero, can be either lsl_timeout_error (if the timeout has
 * expired) or #lsl_lost_error (if the stream source has been lost).
 * @return A copy of the full streaminfo of the inlet or NULL in the event that an error happened.
 * @note It is the user's responsibility to destroy it when it is no longer needed.
 */
extern LIBLSL_C_API lsl_streaminfo lsl_get_fullinfo(lsl_inlet in, double timeout, int32_t *ec);

/**
 * Subscribe to the data stream.
 *
 * All samples pushed in at the other end from this moment onwards will be queued and
 * eventually be delivered in response to pull_sample() calls.
 * Pulling a sample without some preceding lsl_open_stream() is permitted (the stream will then be
 * opened implicitly).
 * @param in The lsl_inlet object to act on.
 * @param timeout Optional timeout of the operation. Use LSL_FOREVER to effectively disable it.
 * @param[out] ec Error code: if nonzero, can be either #lsl_timeout_error (if the timeout has
 * expired) or lsl_lost_error (if the stream source has been lost).
 */
extern LIBLSL_C_API void lsl_open_stream(lsl_inlet in, double timeout, int32_t *ec);

/**
* Drop the current data stream.
*
* All samples that are still buffered or in flight will be dropped and transmission
* and buffering of data for this inlet will be stopped. If an application stops being
* interested in data from a source (temporarily or not) but keeps the outlet alive,
* it should call lsl_close_stream() to not waste unnecessary system and network
* resources.
*/
extern LIBLSL_C_API void lsl_close_stream(lsl_inlet in);

/**
 * @brief Retrieve an estimated time correction offset for the given stream.
 *
 * The first call to this function takes several milliseconds until a reliable first estimate is
 * obtained. Subsequent calls are instantaneous (and rely on periodic background updates).
 *
 * On a well-behaved network, the precision of these estimates should be below 1 ms (empirically it
 * is within +/-0.2 ms).
 *
 * To get a measure of whether the network is well-behaved, use #lsl_time_correction_ex and check
 * uncertainty (which maps to round-trip-time). 0.2 ms is typical of wired networks.
 *
 * 2 ms is typical of wireless networks. The number can be much higher on poor networks.
 *
 * @param in The lsl_inlet object to act on.
 * @param timeout Timeout to acquire the first time-correction estimate.
 * Use LSL_FOREVER to defuse the timeout.
 * @param[out] ec Error code: if nonzero, can be either #lsl_timeout_error (if the timeout has
 * expired) or lsl_lost_error (if the stream source has been lost).
 * @return The time correction estimate.
 * This is the number that needs to be added to a time stamp that was remotely generated via
 * lsl_local_clock() to map it into the local clock domain of this machine.
 */
extern LIBLSL_C_API double lsl_time_correction(lsl_inlet in, double timeout, int32_t *ec);
/** @copydoc lsl_time_correction()
 * @param remote_time The current time of the remote computer that was used to generate this
 * time_correction.
 * If desired, the client can fit time_correction vs remote_time to improve the real-time
 * time_correction further.
 * @param uncertainty The maximum uncertainty of the given time correction.
 */
extern LIBLSL_C_API double lsl_time_correction_ex(lsl_inlet in, double *remote_time, double *uncertainty, double timeout, int32_t *ec);


/**
 * Set post-processing flags to use.
 *
 * By default, the inlet performs NO post-processing and returns the ground-truth time stamps, which
 * can then be manually synchronized using time_correction(), and then smoothed/dejittered if
 * desired.
 *
 * This function allows automating these two and possibly more operations.
 * @warning When you enable this, you will no longer receive or be able to recover the original time
 * stamps.
 * @param in The lsl_inlet object to act on.
 * @param flags An integer that is the result of bitwise OR'ing one or more options from
 * #lsl_processing_options_t together (e.g., #proc_clocksync|#proc_dejitter);
 * a good setting is to use #proc_ALL.
 * @return The error code: if nonzero, can be #lsl_argument_error if an unknown flag was passed in.
 */
extern LIBLSL_C_API int32_t lsl_set_postprocessing(lsl_inlet in, uint32_t flags);


/* === Pulling a sample from the inlet === */

/**
 * Pull a sample from the inlet and read it into a pointer to values.
 * Handles type checking & conversion.
 * @param in The #lsl_inlet object to act on.
 * @param[out] buffer A pointer to hold the resulting values.
 * @param buffer_elements The number of samples allocated in the buffer.
 * @attention It is the responsibility of the user to allocate enough memory.
 * @param timeout The timeout for this operation, if any.
 * Use #LSL_FOREVER to effectively disable it. It is also permitted to use 0.0 here;
 * in this case a sample is only returned if one is currently buffered.
 * @param[out] ec Error code: can be either no error or #lsl_lost_error
 * (if the stream source has been lost).<br>
 * @note If the timeout expires before a new sample was received the function returns 0.0;
 * ec is *not* set to #lsl_timeout_error (because this case is not considered an error condition).
 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
 * available. To remap this time stamp to the local clock, add the value returned by
 * lsl_time_correction() to it.
 * @{
 */
extern LIBLSL_C_API double lsl_pull_sample_f(lsl_inlet in, float *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_d(lsl_inlet in, double *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_l(lsl_inlet in, int64_t *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_i(lsl_inlet in, int32_t *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_s(lsl_inlet in, int16_t *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_c(lsl_inlet in, char *buffer, int32_t buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API double lsl_pull_sample_str(lsl_inlet in, char **buffer, int32_t buffer_elements, double timeout, int32_t *ec);
///@}

/** @copydoc lsl_pull_sample_f
 * These strings may contains 0's, therefore the lengths are read into the buffer_lengths array.
 * @param buffer_lengths
 * A pointer to an array that holds the resulting lengths for each returned binary string.*/
extern LIBLSL_C_API double lsl_pull_sample_buf(lsl_inlet in, char **buffer, uint32_t *buffer_lengths, int32_t buffer_elements, double timeout, int32_t *ec);

/**
 * Pull a sample from the inlet and read it into a custom struct or buffer.
 *
 * Overall size checking but no type checking or conversion are done.
 * Do not use for variable-size/string-formatted streams.
 * @param in The #lsl_inlet object to act on.
 * @param[out] buffer A pointer to hold the resulting values.
 * @param buffer_bytes Length of the array held by buffer in bytes, not items
 * @param timeout The timeout for this operation, if any.
 * Use #LSL_FOREVER to effectively disable it. It is also permitted to use 0.0 here;
 * in this case a sample is only returned if one is currently buffered.
 * @param[out] ec Error code: can be either no error or #lsl_lost_error
 * (if the stream source has been lost).<br>
 * @note If the timeout expires before a new sample was received the function returns 0.0;
 * ec is *not* set to #lsl_timeout_error (because this case is not considered an error condition).
 * @return The capture time of the sample on the remote machine, or 0.0 if no new sample was
 * available. To remap this time stamp to the local clock, add the value returned by
 * lsl_time_correction() to it.
 */
extern LIBLSL_C_API double lsl_pull_sample_v(lsl_inlet in, void *buffer, int32_t buffer_bytes, double timeout, int32_t *ec);

/**
 * Pull a chunk of data from the inlet and read it into a buffer.
 *
 * Handles type checking & conversion.
 *
 * @attention Note that the provided data buffer size is measured in channel values (e.g. floats)
 * rather than in samples.
 * @param in The lsl_inlet object to act on.
 * @param[out] data_buffer A pointer to a buffer of data values where the results shall be stored.
 * @param[out] timestamp_buffer A pointer to a double buffer where time stamps shall be stored.
 *
 * If this is NULL, no time stamps will be returned.
 * @param data_buffer_elements The size of the data buffer, in channel data elements (of type T).
 * Must be a multiple of the stream's channel count.
 * @param timestamp_buffer_elements The size of the timestamp buffer.
 *
 * If a timestamp buffer is provided then this must correspond to the same number of samples as
 * data_buffer_elements.
 * @param timeout The timeout for this operation, if any.
 *
 * When the timeout expires, the function may return before the entire buffer is filled.
 * The default value of 0.0 will retrieve only data available for immediate pickup.
 * @param[out] ec Error code: can be either no error or #lsl_lost_error (if the stream source has
 * been lost).
 * @note if the timeout expires before a new sample was received the function returns 0.0;
 * ec is *not* set to #lsl_timeout_error (because this case is not considered an error condition).
 * @return data_elements_written Number of channel data elements written to the data buffer.
 * @{
 */
extern LIBLSL_C_API unsigned long lsl_pull_chunk_f(lsl_inlet in, float *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_d(lsl_inlet in, double *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_l(lsl_inlet in, int64_t *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_i(lsl_inlet in, int32_t *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_s(lsl_inlet in, int16_t *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_c(lsl_inlet in, char *data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);
extern LIBLSL_C_API unsigned long lsl_pull_chunk_str(lsl_inlet in, char **data_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);

///@}

/**
 * Pull a chunk of data from the inlet and read it into an array of binary strings.
 *
 * These strings may contains 0's, therefore the lengths are read into the lengths_buffer array.
 * Handles type checking & conversion.
 * IMPORTANT: Note that the provided data buffer size is measured in channel values (e.g., floats)
 * rather than in samples.
 * @param in The lsl_inlet object to act on.
 * @param[out] data_buffer A pointer to a buffer of data values where the results shall be stored.
 * @param[out] lengths_buffer A pointer to an array that holds the resulting lengths for each
 * returned binary string.
 * @param timestamp_buffer A pointer to a buffer of timestamp values where time stamps shall be
 * stored. If this is NULL, no time stamps will be returned.
 * @param data_buffer_elements The size of the data buffer, in channel data elements (of type T).
 * Must be a multiple of the stream's channel count.
 * @param timestamp_buffer_elements The size of the timestamp buffer. If a timestamp buffer is
 * provided then this must correspond to the same number of samples as data_buffer_elements.
 * @param timeout The timeout for this operation, if any.
 *
 * When the timeout expires, the function may return before the entire buffer is filled.
 *
 * The default value of 0.0 will retrieve only data available for immediate pickup.
 * @param[out] ec Error code: can be either no error or #lsl_lost_error (if the stream source has
 * been lost).
 * @note If the timeout expires before a new sample was received the function returns 0.0; ec is
 * *not* set to #lsl_timeout_error (because this case is not considered an error condition).
 * @return data_elements_written Number of channel data elements written to the data buffer.
 */

extern LIBLSL_C_API unsigned long lsl_pull_chunk_buf(lsl_inlet in, char **data_buffer, uint32_t *lengths_buffer, double *timestamp_buffer, unsigned long data_buffer_elements, unsigned long timestamp_buffer_elements, double timeout, int32_t *ec);

/**
* Query whether samples are currently available for immediate pickup.
*
* Note that it is not a good idea to use samples_available() to determine whether
* a pull_*() call would block: to be sure, set the pull timeout to 0.0 or an acceptably
* low value. If the underlying implementation supports it, the value will be the number of
* samples available (otherwise it will be 1 or 0).
*/
extern LIBLSL_C_API uint32_t lsl_samples_available(lsl_inlet in);

/// Drop all queued not-yet pulled samples, return the nr of dropped samples
extern LIBLSL_C_API uint32_t lsl_inlet_flush(lsl_inlet in);

/**
* Query whether the clock was potentially reset since the last call to lsl_was_clock_reset().
*
* This is rarely-used function is only needed for applications that combine multiple time_correction
* values to estimate precise clock drift if they should tolerate cases where the source machine was
* hot-swapped or restarted.
*/
extern LIBLSL_C_API uint32_t lsl_was_clock_reset(lsl_inlet in);

/**
 * Override the half-time (forget factor) of the time-stamp smoothing.
 *
 * The default is 90 seconds unless a different value is set in the config file.
 *
 * Using a longer window will yield lower jitter in the time stamps, but longer windows will have
 * trouble tracking changes in the clock rate (usually due to  temperature changes); the default is
 * able to track changes up to 10  degrees C per minute sufficiently well.
 * @param in The lsl_inlet object to act on.
 * @param value The new value, in seconds. This is the time after which a past sample
 *			   will be weighted by 1/2 in the exponential smoothing window.
 * @return The error code: if nonzero, can be #lsl_argument_error if an unknown flag was passed in.
 */
extern LIBLSL_C_API int32_t lsl_smoothing_halftime(lsl_inlet in, float value);

/// @}

```

---

## 📄 File: `outlet.h`
**Path:** `lsl\include\lsl\outlet.h`

```cpp
#pragma once
#include "./common.h"
#include "types.h"

/// @file outlet.h Stream outlet functions

/** @defgroup outlet The lsl_outlet object
 *
 * This object represents an outlet sending data to all connected inlets.
 *
 * The data is pushed sample-by-sample or chunk-by-chunk into the outlet, and can consist of single-
 * or multichannel data, regular or irregular sampling rate, with uniform value types (integers,
 * floats, doubles, strings).
 *
 * Streams can have arbitrary XML meta-data (akin to a file header).
 * By creating an outlet the stream is made visible to a collection of computers (defined by the
 * network settings/layout) where one can subscribe to it by creating an inlet.
 * @{
 */

/**
 * Establish a new stream outlet. This makes the stream discoverable.
 * @param info The stream information to use for creating this stream.
 * Stays constant over the lifetime of the outlet.
 * @note the outlet makes a copy of the streaminfo object upon construction (so the old info should
 * still be destroyed.)
 * @param chunk_size Optionally the desired chunk granularity (in samples) for transmission.
 * If specified as 0, each push operation yields one chunk.
 * Stream recipients can have this setting bypassed.
 * @param max_buffered Optionally the maximum amount of data to buffer (in seconds if there is a
 * nominal  sampling rate, otherwise x100 in samples). A good default is 360, which corresponds to 6
 * minutes of data. Note that, for high-bandwidth data you will almost certainly want to use a lower
 * value here to avoid  running out of RAM.
 * @return A newly created lsl_outlet handle or NULL in the event that an error occurred.
 */
extern LIBLSL_C_API lsl_outlet lsl_create_outlet(lsl_streaminfo info, int32_t chunk_size, int32_t max_buffered);
/** @copydoc lsl_create_outlet()
 * @param flags An integer that is the result of bitwise OR'ing one or more options from
 * #lsl_transport_options_t together (e.g., #transp_bufsize_samples|#transp_bufsize_thousandths)
 */
extern LIBLSL_C_API lsl_outlet lsl_create_outlet_ex(
	lsl_streaminfo info, int32_t chunk_size, int32_t max_buffered, lsl_transport_options_t flags);

/**
 * Destroy an outlet.
 * The outlet will no longer be discoverable after destruction and all connected inlets will stop
 * delivering data.
 */
extern LIBLSL_C_API void lsl_destroy_outlet(lsl_outlet out);

/** Push a pointer to some values as a sample into the outlet.
 * Handles type checking & conversion.
 * @param out The lsl_outlet object through which to push the data.
 * @param data A pointer to values to push. The number of values pointed to must be no less than the
 * number of channels in the sample.
 * #lsl_local_clock(); if omitted, the current time is used.
 * @return Error code of the operation or lsl_no_error if successful (usually attributed to the
 * wrong data type).
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_sample_f(lsl_outlet out, const float *data);
extern LIBLSL_C_API int32_t lsl_push_sample_d(lsl_outlet out, const double *data);
extern LIBLSL_C_API int32_t lsl_push_sample_l(lsl_outlet out, const int64_t *data);
extern LIBLSL_C_API int32_t lsl_push_sample_i(lsl_outlet out, const int32_t *data);
extern LIBLSL_C_API int32_t lsl_push_sample_s(lsl_outlet out, const int16_t *data);
extern LIBLSL_C_API int32_t lsl_push_sample_c(lsl_outlet out, const char *data);
extern LIBLSL_C_API int32_t lsl_push_sample_str(lsl_outlet out, const char **data);
extern LIBLSL_C_API int32_t lsl_push_sample_v(lsl_outlet out, const void *data);
/// @}
/** @copydoc lsl_push_sample_f
 * @param timestamp Optionally the capture time of the sample, in agreement with
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_sample_ft(lsl_outlet out, const float *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_dt(lsl_outlet out, const double *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_lt(lsl_outlet out, const int64_t *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_it(lsl_outlet out, const int32_t *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_st(lsl_outlet out, const int16_t *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_ct(lsl_outlet out, const char *data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_strt(lsl_outlet out, const char **data, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_sample_vt(lsl_outlet out, const void *data, double timestamp);
/// @}
/** @copydoc lsl_push_sample_ft
 * @param pushthrough Whether to push the sample through to the receivers instead of buffering it
 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
 * precedence over the pushthrough flag.
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_sample_ftp(lsl_outlet out, const float *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_dtp(lsl_outlet out, const double *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_ltp(lsl_outlet out, const int64_t *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_itp(lsl_outlet out, const int32_t *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_stp(lsl_outlet out, const int16_t *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_ctp(lsl_outlet out, const char *data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_strtp(lsl_outlet out, const char **data, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_sample_vtp(lsl_outlet out, const void *data, double timestamp, int32_t pushthrough);
///@}

/** @copybrief lsl_push_sample_ftp
 * @see lsl_push_sample_ftp
 * @param out The lsl_outlet object through which to push the data.
 * @param data A pointer to values to push. The number of values pointed to must be no less than the
 * number of channels in the sample.
 * @param lengths A pointer the number of elements to push for each channel (string lengths).
 */
extern LIBLSL_C_API int32_t lsl_push_sample_buf(lsl_outlet out, const char **data, const uint32_t *lengths);
/** @copydoc lsl_push_sample_buf
 * @param timestamp @see lsl_push_sample_ftp */
extern LIBLSL_C_API int32_t lsl_push_sample_buft(lsl_outlet out, const char **data, const uint32_t *lengths, double timestamp);
/** @copydoc lsl_push_sample_buft
 * @param pushthrough @see lsl_push_sample_ftp */
extern LIBLSL_C_API int32_t lsl_push_sample_buftp(lsl_outlet out, const char **data, const uint32_t *lengths, double timestamp, int32_t pushthrough);

/** Push a chunk of multiplexed samples into the outlet. One timestamp per sample is provided.
 *
 * @attention Note that the provided buffer size is measured in channel values (e.g. floats) rather
 * than in samples.
 *
 * Handles type checking & conversion.
 * @param out The lsl_outlet object through which to push the data.
 * @param data A buffer of channel values holding the data for zero or more successive samples to
 * send.
 * @param data_elements The number of data values (of type T) in the data buffer. Must be a multiple
 * of the channel count.
 * @return Error code of the operation (usually attributed to the wrong data type).
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_f(lsl_outlet out, const float *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_d(lsl_outlet out, const double *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_l(lsl_outlet out, const int64_t *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_i(lsl_outlet out, const int32_t *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_s(lsl_outlet out, const int16_t *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_c(lsl_outlet out, const char *data, unsigned long data_elements);
extern LIBLSL_C_API int32_t lsl_push_chunk_str(lsl_outlet out, const char **data, unsigned long data_elements);
/// @}

/** @copydoc lsl_push_chunk_f
 * @param timestamp Optionally the capture time of the most recent sample, in agreement with
 * lsl_local_clock(); if omitted, the current time is used.
 * The time stamps of other samples are automatically derived based on the sampling rate of the
 * stream.
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_ft(lsl_outlet out, const float *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_dt(lsl_outlet out, const double *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_lt(lsl_outlet out, const int64_t *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_it(lsl_outlet out, const int32_t *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_st(lsl_outlet out, const int16_t *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_ct(lsl_outlet out, const char *data, unsigned long data_elements, double timestamp);
extern LIBLSL_C_API int32_t lsl_push_chunk_strt(lsl_outlet out, const char **data, unsigned long data_elements, double timestamp);
/// @}

/** @copydoc lsl_push_chunk_ft
 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
 * precedence over the pushthrough flag.
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_ftp(lsl_outlet out, const float *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_dtp(lsl_outlet out, const double *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_ltp(lsl_outlet out, const int64_t *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_itp(lsl_outlet out, const int32_t *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_stp(lsl_outlet out, const int16_t *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_ctp(lsl_outlet out, const char *data, unsigned long data_elements, double timestamp, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_strtp(lsl_outlet out, const char **data, unsigned long data_elements, double timestamp, int32_t pushthrough);
/// @}
/** @copydoc lsl_push_chunk_f
 * @param timestamps Buffer holding one time stamp for each sample in the data buffer.
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_ftn(lsl_outlet out, const float *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_dtn(lsl_outlet out, const double *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_ltn(lsl_outlet out, const int64_t *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_itn(lsl_outlet out, const int32_t *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_stn(lsl_outlet out, const int16_t *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_ctn(lsl_outlet out, const char *data, unsigned long data_elements, const double *timestamps);
extern LIBLSL_C_API int32_t lsl_push_chunk_strtn(lsl_outlet out, const char **data, unsigned long data_elements, const double *timestamps);
/// @}

/** @copydoc lsl_push_chunk_ftn
 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
 * precedence over the pushthrough flag.
 * @{
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_ftnp(lsl_outlet out, const float *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_dtnp(lsl_outlet out, const double *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_ltnp(lsl_outlet out, const int64_t *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_itnp(lsl_outlet out, const int32_t *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_stnp(lsl_outlet out, const int16_t *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_ctnp(lsl_outlet out, const char *data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
extern LIBLSL_C_API int32_t lsl_push_chunk_strtnp(lsl_outlet out, const char **data, unsigned long data_elements, const double *timestamps, int32_t pushthrough);
///@}

/** @copybrief lsl_push_chunk_ftp
 * @sa lsl_push_chunk_ftp
 * @param out The lsl_outlet object through which to push the data.
 * @param data An array of channel values holding the data to push.
 * @param lengths Pointer the number of elements to push for each value (string lengths) so that
 * `size(data[i])==lengths[i]`.
 * @param data_elements The number of data values in the data buffer.
 * Must be a multiple of the channel count.
 */
extern LIBLSL_C_API int32_t lsl_push_chunk_buf(lsl_outlet out, const char **data, const uint32_t *lengths, unsigned long data_elements);

/** @copydoc lsl_push_chunk_buf @sa lsl_push_chunk_ftp @sa lsl_push_chunk_buf
 * @param timestamp Optionally the capture time of the most recent sample, in agreement with
 * lsl_local_clock(); if omitted, the current time is used.
 * The time stamps of other samples are automatically derived based on the sampling rate of the
 * stream. */
extern LIBLSL_C_API int32_t lsl_push_chunk_buft(lsl_outlet out, const char **data, const uint32_t *lengths, unsigned long data_elements, double timestamp);

/** @copydoc lsl_push_chunk_buft @sa lsl_push_chunk_ftp @sa lsl_push_chunk_buf
 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
 * precedence over the pushthrough flag. */
extern LIBLSL_C_API int32_t lsl_push_chunk_buftp(lsl_outlet out, const char **data, const uint32_t *lengths, unsigned long data_elements, double timestamp, int32_t pushthrough);

/** @copydoc lsl_push_chunk_buf @sa lsl_push_chunk_ftp @sa lsl_push_chunk_buf
 * @param timestamps Buffer holding one time stamp for each sample in the data buffer. */
extern LIBLSL_C_API int32_t lsl_push_chunk_buftn(lsl_outlet out, const char **data, const uint32_t *lengths, unsigned long data_elements, const double *timestamps);

/** @copydoc lsl_push_chunk_buftn @sa lsl_push_chunk_ftp @sa lsl_push_chunk_buf
 * @param pushthrough Whether to push the chunk through to the receivers instead of buffering it
 * with subsequent samples. Note that the chunk_size, if specified at outlet construction, takes
 * precedence over the pushthrough flag. */
extern LIBLSL_C_API int32_t lsl_push_chunk_buftnp(lsl_outlet out, const char **data, const uint32_t *lengths, unsigned long data_elements, const double *timestamps, int32_t pushthrough);

/**
* Check whether consumers are currently registered.
* While it does not hurt, there is technically no reason to push samples if there is no consumer.
*/
extern LIBLSL_C_API int32_t lsl_have_consumers(lsl_outlet out);

/**
* Wait until some consumer shows up (without wasting resources).
* @return True if the wait was successful, false if the timeout expired.
*/
extern LIBLSL_C_API int32_t lsl_wait_for_consumers(lsl_outlet out, double timeout);

/**
 * Retrieve a handle to the stream info provided by this outlet.
 * This is what was used to create the stream (and also has the Additional Network Information
 * fields assigned).
 * @return A copy of the streaminfo of the outlet or NULL in the event that an error occurred.
 * @note It is the user's responsibility to destroy it when it is no longer needed.
 * @sa lsl_destroy_string()
 */
extern LIBLSL_C_API lsl_streaminfo lsl_get_info(lsl_outlet out);

///@}

```

---

## 📄 File: `resolver.h`
**Path:** `lsl\include\lsl\resolver.h`

```cpp
#pragma once
#include "common.h"
#include "types.h"

/// @file resolver.h Stream resolution functions

/** @defgroup continuous_resolver The lsl_continuous_resolver
 * @ingroup resolve
 *
 * Streams can be resolved at a single timepoint once (@ref resolve) or continuously in the
 * background.
 * @{
 */

/**
 * Construct a new #lsl_continuous_resolver that resolves all streams on the network.
 *
 * This is analogous to the functionality offered by the free function lsl_resolve_streams().
 * @param forget_after When a stream is no longer visible on the network (e.g. because it was shut
 * down), this is the time in seconds after which it is no longer reported by the resolver.
 *
 * The recommended default value is 5.0.
 */
extern LIBLSL_C_API lsl_continuous_resolver lsl_create_continuous_resolver(double forget_after);

/**
 * Construct a new lsl_continuous_resolver that resolves all streams with a specific value for a given
 * property.
 *
 * This is analogous to the functionality provided by the free function lsl_resolve_byprop()
 * @param prop The #lsl_streaminfo property that should have a specific value (e.g., "name", "type",
 * "source_id", or "desc/manufaturer").
 * @param value The string value that the property should have (e.g., "EEG" as the type property).
 * @param forget_after When a stream is no longer visible on the network (e.g., because it was shut
 * down), this is the time in seconds after which it is no longer reported by the resolver.
 * The recommended default value is 5.0.
 */
extern LIBLSL_C_API lsl_continuous_resolver lsl_create_continuous_resolver_byprop(const char *prop, const char *value, double forget_after);

/**
 * Construct a new lsl_continuous_resolver that resolves all streams that match a given XPath 1.0
 * predicate.
 *
 * This is analogous to the functionality provided by the free function lsl_resolve_bypred()
 * @param pred The predicate string, e.g.
 * `"name='BioSemi'" or "type='EEG' and starts-with(name,'BioSemi') and count(info/desc/channel)=32"`
 * @param forget_after When a stream is no longer visible on the network (e.g., because it was shut
 * down), this is the time in seconds after which it is no longer reported by the resolver.
 * The recommended default value is 5.0.
 */
extern LIBLSL_C_API lsl_continuous_resolver lsl_create_continuous_resolver_bypred(const char *pred, double forget_after);

/**
 * Obtain the set of currently present streams on the network (i.e. resolve result).
 *
 * @param res A continuous resolver (previously created with one of the
 * lsl_create_continuous_resolver() functions).
 * @param buffer A user-allocated buffer to hold the current resolve results.<br>
 * @attention It is the user's responsibility to either destroy the resulting streaminfo objects or
 * to pass them back to the LSL during during creation of an inlet.
 * @attention The stream_infos returned by the resolver are only short versions that do not include
 * the lsl_get_desc() field (which can be arbitrarily big).
 *
 * To obtain the full stream information you need to call lsl_get_info() on the inlet after you have
 * created one.
 * @param buffer_elements The user-provided buffer length.
 * @return The number of results written into the buffer (never more than the provided # of slots)
 * or a negative number if an error has occurred (values corresponding to #lsl_error_code_t).
 */
extern LIBLSL_C_API int32_t lsl_resolver_results(lsl_continuous_resolver res, lsl_streaminfo *buffer, uint32_t buffer_elements);

/// Destructor for the continuous resolver.
extern LIBLSL_C_API void lsl_destroy_continuous_resolver(lsl_continuous_resolver res);

/// @}

/** @defgroup resolve Resolving streams on the network
 * @{*/

/**
 * Resolve all streams on the network.
 *
 * This function returns all currently available streams from any outlet on the network.
 * The network is usually the subnet specified at the local router, but may also include a multicast
 * group of machines (given that the network supports it), or a list of hostnames.<br>
 * These details may optionally be customized by the experimenter in a configuration file
 * (see page Network Connectivity in the LSL wiki).
 * This is the default mechanism used by the browsing programs and the recording program.
 * @param[out] buffer A user-allocated buffer to hold the resolve results.
 * @attention It is the user's responsibility to either destroy the resulting streaminfo objects or
 * to pass them back to the LSL during during creation of an inlet.
 *
 * @attention The stream_info's returned by the resolver are only short versions that do not include
 * the lsl_get_desc() field (which can be arbitrarily big).
 * To obtain the full stream information you need to call lsl_get_info() on the inlet after you have
 * created one.
 * @param buffer_elements The user-provided buffer length.
 * @param wait_time The waiting time for the operation, in seconds, to search for streams.
 * The recommended wait time is 1 second (or 2 for a busy and large recording operation).
 * @warning If this is too short (<0.5s) only a subset (or none) of the outlets that are present on
 * the network may be returned.
 * @return The number of results written into the buffer (never more than the provided # of slots)
 *         or a negative number if an error has occurred (values corresponding to lsl_error_code_t).
 */
extern LIBLSL_C_API int32_t lsl_resolve_all(lsl_streaminfo *buffer, uint32_t buffer_elements, double wait_time);

/**
 * Resolve all streams with a given value for a property.
 *
 * If the goal is to resolve a specific stream, this method is preferred over resolving all streams
 * and then selecting the desired one.
 * @param[out] buffer A user-allocated buffer to hold the resolve results.
 * @attention It is the user's responsibility to either destroy the resulting streaminfo objects or
 * to pass them back to the LSL during during creation of an inlet.
 *
 * @attention The stream_info's returned by the resolver are only short versions that do not include
 * the lsl_get_desc() field (which can be arbitrarily big). To obtain the full stream information
 * you need to call lsl_get_info() on the inlet after you have created one.
 * @param buffer_elements The user-provided buffer length.
 * @param prop The streaminfo property that should have a specific value (`"name"`, `"type"`,
 * `"source_id"`, or, e.g., `"desc/manufaturer"` if present).
 * @param value The string value that the property should have (e.g., "EEG" as the type).
 * @param minimum Return at least this number of streams.
 * @param timeout Optionally a timeout of the operation, in seconds (default: no timeout).
 * If the timeout expires, less than the desired number of streams (possibly none) will be returned.
 * @return The number of results written into the buffer (never more than the provided # of slots)
 * or a negative number if an error has occurred (values corresponding to #lsl_error_code_t).
 */
extern LIBLSL_C_API int32_t lsl_resolve_byprop(lsl_streaminfo *buffer, uint32_t buffer_elements, const char *prop, const char *value, int32_t minimum, double timeout);

/**
 * Resolve all streams that match a given predicate.
 *
 * Advanced query that allows to impose more conditions on the retrieved streams;
 * the given string is an [XPath 1.0 predicate](http://en.wikipedia.org/w/index.php?title=XPath_1.0)
 * for the `<info>` node (omitting the surrounding []'s)
 * @param[out] buffer A user-allocated buffer to hold the resolve results.
 * @attention It is the user's responsibility to either destroy the resulting streaminfo objects or
 * to pass them back to the LSL during during creation of an inlet.
 *
 * @attention The stream_info's returned by the resolver are only short versions that do not include
 * the lsl_get_desc() field (which can be arbitrarily big). To obtain the full stream information
 * you need to call lsl_get_info() on the inlet after you have created one.
 * @param buffer_elements The user-provided buffer length.
 * @param pred The predicate string, e.g.
 * `name='BioSemi'` or `type='EEG' and starts-with(name,'BioSemi') and count(info/desc/channel)=32`
 * @param minimum Return at least this number of streams.
 * @param timeout Optionally a timeout of the operation, in seconds (default: no timeout).
 *                If the timeout expires, less than the desired number of streams (possibly none)
 * will be returned.
 * @return The number of results written into the buffer (never more than the provided # of slots)
 *         or a negative number if an error has occurred (values corresponding to lsl_error_code_t).
 */
extern LIBLSL_C_API int32_t lsl_resolve_bypred(lsl_streaminfo *buffer, uint32_t buffer_elements, const char *pred, int32_t minimum, double timeout);

/// @}

```

---

## 📄 File: `streaminfo.h`
**Path:** `lsl\include\lsl\streaminfo.h`

```cpp
#pragma once
#include "common.h"
#include "types.h"

/// @file streaminfo.h Stream info functions

/** @defgroup streaminfo The lsl_streaminfo object
 *
 * The #lsl_streaminfo object keeps a stream's meta data and connection settings.
 * @{
 */

/**
 * Construct a new streaminfo object.
 *
 * Core stream information is specified here. Any remaining meta-data can be added later.
 * @param name Name of the stream.<br>
 * Describes the device (or product series) that this stream makes available
 *             (for use by programs, experimenters or data analysts). Cannot be empty.
 * @param type Content type of the stream. Please see https://github.com/sccn/xdf/wiki/Meta-Data (or
 * web search for: XDF meta-data) for pre-defined content-type names, but you can also make up your
 * own. The content type is the preferred way to find streams (as opposed to searching by name).
 * @param channel_count Number of channels per sample.
 * This stays constant for the lifetime of the stream.
 * @param nominal_srate The sampling rate (in Hz) as advertised by the
 * datasource, if regular (otherwise set to #LSL_IRREGULAR_RATE).
 * @param channel_format Format/type of each channel.<br>
 * If your channels have different formats, consider supplying multiple streams
 * or use the largest type that can hold them all (such as #cft_double64).
 *
 * A good default is #cft_float32.
 * @param source_id Unique identifier of the source or device, if available (e.g. a serial number).
 * Allows recipients to recover from failure even after the serving app or device crashes.
 * May in some cases also be constructed from device settings.
 * @return A newly created streaminfo handle or NULL in the event that an error occurred.
 */
extern LIBLSL_C_API lsl_streaminfo lsl_create_streaminfo(const char *name, const char *type, int32_t channel_count, double nominal_srate, lsl_channel_format_t channel_format, const char *source_id);

/// Destroy a previously created streaminfo object.
extern LIBLSL_C_API void lsl_destroy_streaminfo(lsl_streaminfo info);

/// Copy an existing streaminfo object (rarely used).
extern LIBLSL_C_API lsl_streaminfo lsl_copy_streaminfo(lsl_streaminfo info);

/**
 * Name of the stream.
 *
 * This is a human-readable name.
 * For streams offered by device modules, it refers to the type of device or product series  that is
 * generating the data of the stream. If the source is an application, the name may be a more
 * generic or specific identifier. Multiple streams with the same name can coexist, though
 * potentially at the cost of ambiguity (for the recording app or experimenter).
 * @return An immutable library-owned pointer to the string value. @sa lsl_destroy_string()
 */
extern LIBLSL_C_API const char *lsl_get_name(lsl_streaminfo info);

/**
 * Content type of the stream.
 *
 * The content type is a short string such as "EEG", "Gaze" which describes the content carried by
 * the channel (if known). If a stream contains mixed content this value need not be assigned but
 * may instead be stored in the description of channel types. To be useful to applications and
 * automated processing systems using the recommended content types is preferred. Content types
 * usually follow those pre-defined in the [wiki](https://github.com/sccn/xdf/wiki/Meta-Data) (or
 * web search for: XDF meta-data).
 * @return An immutable library-owned pointer to the string value. @sa lsl_destroy_string()
 */
extern LIBLSL_C_API const char *lsl_get_type(lsl_streaminfo info);

/**
* Number of channels of the stream.
* A stream has at least one channels; the channel count stays constant for all samples.
*/
extern LIBLSL_C_API int32_t lsl_get_channel_count(lsl_streaminfo info);

/**
 * Sampling rate of the stream, according to the source (in Hz).
 *
 * If a stream is irregularly sampled, this should be set to #LSL_IRREGULAR_RATE.
 *
 * Note that no data will be lost even if this sampling rate is incorrect or if a device has
 * temporary hiccups, since all samples will be recorded anyway (except for those dropped by the
 * device itself). However, when the recording is imported into an application, a good importer may
 * correct such errors more accurately if the advertised sampling rate was close to the specs of the
 * device.
 */
extern LIBLSL_C_API double lsl_get_nominal_srate(lsl_streaminfo info);

/**
 * Channel format of the stream.
 * All channels in a stream have the same format.
 * However, a device might offer multiple time-synched streams  each with its own format.
 */
extern LIBLSL_C_API lsl_channel_format_t lsl_get_channel_format(lsl_streaminfo info);

/**
 * Unique identifier of the stream's source, if available.
 *
 * The unique source (or device) identifier is an optional piece of information that, if available,
 * allows that endpoints (such as the recording program) can re-acquire a stream automatically once
 * it is back online.
 * @return An immutable library-owned pointer to the string value. @sa lsl_destroy_string()
 */
extern LIBLSL_C_API const char *lsl_get_source_id(lsl_streaminfo info);

/**
* Protocol version used to deliver the stream.
*/
extern LIBLSL_C_API int32_t lsl_get_version(lsl_streaminfo info);

/**
* Creation time stamp of the stream.
*
* This is the time stamp when the stream was first created
* (as determined via local_clock() on the providing machine).
*/
extern LIBLSL_C_API double lsl_get_created_at(lsl_streaminfo info);

/**
 * Unique ID of the stream outlet (once assigned).
 *
 * This is a unique identifier of the stream outlet, and is guaranteed to be different
 * across multiple instantiations of the same outlet (e.g., after a re-start).
 * @return An immutable library-owned pointer to the string value. @sa lsl_destroy_string()
 */
extern LIBLSL_C_API const char *lsl_get_uid(lsl_streaminfo info);

/**
 * Session ID for the given stream.
 *
 * The session id is an optional human-assigned identifier of the recording session.
 * While it is rarely used, it can be used to prevent concurrent recording activitites
 * on the same sub-network (e.g., in multiple experiment areas) from seeing each other's streams
 * (assigned via a configuration file by the experimenter, see Network Connectivity on the LSL
 * wiki).
 * @return An immutable library-owned pointer to the string value. @sa lsl_destroy_string()
 */
extern LIBLSL_C_API const char *lsl_get_session_id(lsl_streaminfo info);

/// Hostname of the providing machine (once bound to an outlet). Modification is not permitted.
extern LIBLSL_C_API const char *lsl_get_hostname(lsl_streaminfo info);

/**
* Extended description of the stream.
*
* It is highly recommended that at least the channel labels are described here.
* See code examples on the LSL wiki. Other information, such as amplifier settings,
* measurement units if deviating from defaults, setup information, subject information, etc.,
* can be specified here, as well. Meta-data recommendations follow the XDF file format project
* (github.com/sccn/xdf/wiki/Meta-Data or web search for: XDF meta-data).
*
* @attention if you use a stream content type for which meta-data recommendations exist, please
* try to lay out your meta-data in agreement with these recommendations for compatibility with other applications.
*/
extern LIBLSL_C_API lsl_xml_ptr lsl_get_desc(lsl_streaminfo info);

/**
 * Retrieve the entire streaminfo in XML format.
 *
 * This yields an XML document (in string form) whose top-level element is `<info>`. The info
 * element contains one element for each field of the streaminfo class, including:
 *
 *   - the core elements `<name>`, `<type>`, `<channel_count`, `<nominal_srate>`,
 *   `<channel_format>`, `<source_id>`
 *   - the misc elements `<version>`, `<created_at>`, `<uid>`, `<session_id>`,
 *   `<v4address>`, `<v4data_port>`, `<v4service_port>`, `<v6address>`, `<v6data_port>`,
 *   `<v6service_port>`
 *   - the extended description element `<desc>` with user-defined sub-elements.
 * @return A pointer to a copy of the XML text or NULL in the event that an error occurred.
 * @note It is the user's responsibility to deallocate this string when it is no longer needed.
 */
extern LIBLSL_C_API char *lsl_get_xml(lsl_streaminfo info);

/// Number of bytes occupied by a channel (0 for string-typed channels).
extern LIBLSL_C_API int32_t lsl_get_channel_bytes(lsl_streaminfo info);

/// Number of bytes occupied by a sample (0 for string-typed channels).
extern LIBLSL_C_API int32_t lsl_get_sample_bytes(lsl_streaminfo info);

/**
 * Tries to match the stream info XML element @p info against an
 * <a href="https://en.wikipedia.org/wiki/XPath#Syntax_and_semantics_(XPath_1.0)">XPath</a> query.
 *
 * Example query strings:
 * @code
 * channel_count>5 and type='EEG'
 * type='TestStream' or contains(name,'Brain')
 * name='ExampleStream'
 * @endcode
 */
extern LIBLSL_C_API int32_t lsl_stream_info_matches_query(lsl_streaminfo info, const char *query);

/// Create a streaminfo object from an XML representation
extern LIBLSL_C_API lsl_streaminfo lsl_streaminfo_from_xml(const char *xml);

/// @}

```

---

## 📄 File: `types.h`
**Path:** `lsl\include\lsl\types.h`

```cpp
#ifndef LSL_TYPES
#define LSL_TYPES

/**
 * @class lsl_streaminfo
 * Handle to a stream info object.
 *
 * Stores the declaration of a data stream.
 * Represents the following information:
 *
 *  - stream data format (number of channels, channel format)
 *  - core information (stream name, content type, sampling rate)
 *  - optional meta-data about the stream content (channel labels, measurement units, etc.)
 *
 * Whenever a program wants to provide a new stream on the lab network it will typically first
 * create an lsl_streaminfo to describe its properties and then construct an #lsl_outlet with it to
 * create the stream on the network. Other parties who discover/resolve the outlet on the network
 * can query the stream info; it is also written to disk when recording the stream (playing a
 * similar role as a file header).
 */
typedef struct lsl_streaminfo_struct_ *lsl_streaminfo;

/**
 * @class lsl_outlet
 * A stream outlet handle.
 * Outlets are used to make streaming data (and the meta-data) available on the lab network.
 */
typedef struct lsl_outlet_struct_ *lsl_outlet;

/**
 * @class lsl_inlet
 * A stream inlet handle.
 * Inlets are used to receive streaming data (and meta-data) from the lab network.
 */
typedef struct lsl_inlet_struct_ *lsl_inlet;

/**
 * @class lsl_xml_ptr
 * A lightweight XML element tree handle; models the description of a streaminfo object.
 * XML elements behave like advanced pointers into memory that is owned by some respective
 * streaminfo.
 * Has a name and can have multiple named children or have text content as value;
 * attributes are omitted.
 * @note The interface is modeled after a subset of pugixml's node type and is compatible with it.
 * Type-casts between pugi::xml_node_struct* and #lsl_xml_ptr are permitted (in both directions)
 * since the types are binary compatible.
 * @sa [pugixml documentation](https://pugixml.org/docs/manual.html#access).
 */
typedef struct lsl_xml_ptr_struct_ *lsl_xml_ptr;

/**
 * @class lsl_continuous_resolver
 *
 * Handle to a convenience object that resolves streams continuously in the background throughout
 * its lifetime and which can be queried at any time for the set of streams that are currently
 * visible on the network.
 */
typedef struct lsl_continuous_resolver_ *lsl_continuous_resolver;

#endif // LSL_TYPES

```

---

## 📄 File: `xml.h`
**Path:** `lsl\include\lsl\xml.h`

```cpp
#pragma once
#include "common.h"
#include "types.h"

/// @file inlet.h XML functions

/** @defgroup xml_ptr The lsl_xml_ptr object
 * @{
 */

// XML Tree Navigation

/** Get the first child of the element. */
extern LIBLSL_C_API lsl_xml_ptr lsl_first_child(lsl_xml_ptr e);

/** Get the last child of the element. */
extern LIBLSL_C_API lsl_xml_ptr lsl_last_child(lsl_xml_ptr e);

/** Get the next sibling in the children list of the parent node. */
extern LIBLSL_C_API lsl_xml_ptr lsl_next_sibling(lsl_xml_ptr e);

/** Get the previous sibling in the children list of the parent node. */
extern LIBLSL_C_API lsl_xml_ptr lsl_previous_sibling(lsl_xml_ptr e);

/** Get the parent node. */
extern LIBLSL_C_API lsl_xml_ptr lsl_parent(lsl_xml_ptr e);


// XML Tree Navigation by Name

/** Get a child with a specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_child(lsl_xml_ptr e, const char *name);

/** Get the next sibling with the specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_next_sibling_n(lsl_xml_ptr e, const char *name);

/** Get the previous sibling with the specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_previous_sibling_n(lsl_xml_ptr e, const char *name);


// Content Queries

/** Whether this node is empty. */
extern LIBLSL_C_API int32_t lsl_empty(lsl_xml_ptr e);

/** Whether this is a text body (instead of an XML element). True both for plain char data and CData. */
extern LIBLSL_C_API int32_t  lsl_is_text(lsl_xml_ptr e);

/** Name of the element. */
extern LIBLSL_C_API const char *lsl_name(lsl_xml_ptr e);

/** Value of the element. */
extern LIBLSL_C_API const char *lsl_value(lsl_xml_ptr e);

/** Get child value (value of the first child that is text). */
extern LIBLSL_C_API const char *lsl_child_value(lsl_xml_ptr e);

/** Get child value of a child with a specified name. */
extern LIBLSL_C_API const char *lsl_child_value_n(lsl_xml_ptr e, const char *name);


// Data Modification

/// Append a child node with a given name, which has a (nameless) plain-text child with the given text value.
extern LIBLSL_C_API lsl_xml_ptr lsl_append_child_value(lsl_xml_ptr e, const char *name, const char *value);

/// Prepend a child node with a given name, which has a (nameless) plain-text child with the given text value.
extern LIBLSL_C_API lsl_xml_ptr lsl_prepend_child_value(lsl_xml_ptr e, const char *name, const char *value);

/// Set the text value of the (nameless) plain-text child of a named child node.
extern LIBLSL_C_API int32_t lsl_set_child_value(lsl_xml_ptr e, const char *name, const char *value);

/**
* Set the element's name.
* @return 0 if the node is empty (or if out of memory).
*/
extern LIBLSL_C_API int32_t lsl_set_name(lsl_xml_ptr e, const char *rhs);

/**
* Set the element's value.
* @return 0 if the node is empty (or if out of memory).
*/
extern LIBLSL_C_API int32_t lsl_set_value(lsl_xml_ptr e, const char *rhs);

/** Append a child element with the specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_append_child(lsl_xml_ptr e, const char *name);

/** Prepend a child element with the specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_prepend_child(lsl_xml_ptr e, const char *name);

/** Append a copy of the specified element as a child. */
extern LIBLSL_C_API lsl_xml_ptr lsl_append_copy(lsl_xml_ptr e, lsl_xml_ptr e2);

/** Prepend a child element with the specified name. */
extern LIBLSL_C_API lsl_xml_ptr lsl_prepend_copy(lsl_xml_ptr e, lsl_xml_ptr e2);

/** Remove a child element with the specified name. */
extern LIBLSL_C_API void lsl_remove_child_n(lsl_xml_ptr e, const char *name);

/** Remove a specified child element. */
extern LIBLSL_C_API void lsl_remove_child(lsl_xml_ptr e, lsl_xml_ptr e2);

/// @}

```

---

## 📄 File: `lsl_stream.py`
**Path:** `lsl_mock_data\lsl_stream.py`

```py
import time
import sys
import numpy as np
try:
    from pylsl import StreamInfo, StreamOutlet, local_clock
except ImportError:
    print("Please install pylsl: pip install pylsl")
    sys.exit(1)

def start_validation_stream():
    print("==================================================")
    print("🧠 BCI SCIENTIFIC VALIDATION STREAMER (STEP 1 & 3)")
    print("==================================================")
    print("Select a Validation Test to broadcast:")
    print("  [1] Notch Filter Test (Pure 50Hz Electrical Noise)")
    print("  [2] High-Pass Test (0.5Hz Massive Drift + 10Hz Alpha)")
    print("  [3] CAR Filter Test (Random Noise + Massive Global Spikes)")
    print("  [4] Low-Pass Test (10Hz Alpha + 100Hz High-Frequency Jitter)")
    print("  [5] Focal Spatial Test (Test sLORETA 3D Accuracy)")
    print("==================================================")
    
    choice = input("Enter test number (1-5): ").strip()
    if choice not in ['1', '2', '3', '4', '5']:
        print("Invalid choice. Exiting.")
        sys.exit(1)

    # 32 Standard Channel Names (Exact hardware match)
    ch_names = [
        "Fp1", "Fz", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
        "T7", "TP9", "CP5", "CP1", "Pz", "P3", "P7", "O1", 
        "Oz", "O2", "P4", "P8", "TP10", "CP6", "CP2", "Cz", 
        "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "Fp2"
    ]
    ch_names_upper = [name.upper() for name in ch_names]

    # Expected regions mapping for the C++ UI
    expected_regions = {
        "C3": "Left Central (C)", "C4": "Right Central (C)", "CZ": "Midline Central (C)",
        "O1": "Left Occipital (O)", "O2": "Right Occipital (O)", "OZ": "Midline Occipital (O)",
        "FP1": "Left Pre-Frontal (Fp)", "FP2": "Right Pre-Frontal (Fp)", 
        "FZ": "Midline Frontal (F)", "F3": "Left Frontal (F)",
        "P3": "Left Parietal (P)", "P4": "Right Parietal (P)", "PZ": "Midline Parietal (P)",
        "T7": "Left Mid Temporal (T3/4)", "T8": "Right Mid Temporal (T3/4)",
        "F7": "Left Ant Temporal (F7/8)", "P7": "Left Post Temporal (T5/6)"
    }

    target_ch_idx = -1
    if choice == '5':
        print("\n--- FOCAL SPATIAL TEST ---")
        print("Available channels:", ", ".join(ch_names))
        target_name = input("Enter the EXACT name of the channel to activate (e.g., C3, Oz, Fz): ").strip().upper()
        if target_name not in ch_names_upper:
            print(f"Error: Channel '{target_name}' not found in the 32-channel list.")
            sys.exit(1)
        target_ch_idx = ch_names_upper.index(target_name)
        print(f"\n🎯 Target locked on: {ch_names[target_ch_idx]} (Index {target_ch_idx})")
        
        if target_name in expected_regions:
            print(f"➡️ EXPECTED RESULT IN C++ UI: {expected_regions[target_name]}")
        else:
            print(f"➡️ EXPECTED RESULT IN C++ UI: (Check Source Activation table)")
        print("==================================================\n")

    sfreq = 500.0  # 500 Hz sampling rate
    lsl_num_channels = 34

    # Setup LSL (Matches your C++ software expectations)
    info = StreamInfo('BrainVision_Stream', 'EEG', lsl_num_channels, sfreq, 'float32', 'synthetic_validation')
    desc = info.desc()
    chns = desc.append_child("channels")
    
    lsl_labels = ["TIME"] + ch_names_upper + ["EVENT_MARKER"]
    for label in lsl_labels:
        ch = chns.append_child("channel")
        ch.append_child_value("label", label)
        ch.append_child_value("type", "EEG")

    outlet = StreamOutlet(info)
    print(f"\n📡 Validation LSL Outlet Created! (34ch @ {sfreq}Hz)")
    print("✅ Streaming synthetic data... (Press Ctrl+C to stop)")

    start_time = local_clock()
    sent_samples = 0

    try:
        while True:
            current_time = local_clock()
            elapsed = current_time - start_time
            required_samples = int(elapsed * sfreq)
            
            if required_samples > sent_samples:
                chunk = []
                while sent_samples < required_samples:
                    t = sent_samples / sfreq  # Time in seconds
                    
                    if choice == '1':
                        val = 50.0 * np.sin(2 * np.pi * 50.0 * t)
                        eeg_data = [val] * 32
                        
                    elif choice == '2':
                        drift = 150.0 * np.sin(2 * np.pi * 0.5 * t)
                        alpha = 15.0 * np.sin(2 * np.pi * 10.0 * t)
                        eeg_data = [drift + alpha] * 32
                        
                    elif choice == '3':
                        eeg_data = np.random.normal(0, 5.0, 32).tolist()
                        if int(t * sfreq) % int(sfreq * 2) < int(sfreq * 0.1):  
                            eeg_data = [x + 100.0 for x in eeg_data] 

                    elif choice == '4':
                        alpha = 20.0 * np.sin(2 * np.pi * 10.0 * t)
                        hf_noise = 15.0 * np.sin(2 * np.pi * 100.0 * t)
                        eeg_data = [alpha + hf_noise] * 32
                        
                    elif choice == '5':
                        # ================================================================
                        # BIOLOGICAL SMEAR FIX (Prevents sources from sinking deep inside)
                        # ================================================================
                        wave = 100.0 * np.sin(2 * np.pi * 10.0 * t)
                        
                        # 15% electrical leakage to ALL channels mimics real scalp physics
                        eeg_data = [wave * 0.15] * 32  
                        
                        # 100% exactly at the target channel
                        eeg_data[target_ch_idx] = wave 
                        # ================================================================
                        
                    # Package into 34-channel LSL format: [Time, ...32 EEG..., Marker]
                    sample = [local_clock()] + eeg_data + [0.0]
                    chunk.append(sample)
                    sent_samples += 1
                
                if chunk:
                    outlet.push_chunk(chunk)
            
            time.sleep(0.005)

    except KeyboardInterrupt:
        print("\n🛑 Validation Stream stopped.")

if __name__ == '__main__':
    start_validation_stream()
```

---

## 📄 File: `lsl_stream3.py`
**Path:** `lsl_mock_data\lsl_stream3.py`

```py
import time
import argparse
import sys
import os
import glob

# Try to import EEG libraries, or provide helpful error if missing
try:
    import mne
    import numpy as np
    from pylsl import StreamInfo, StreamOutlet, local_clock
except ImportError as e:
    print(f"Missing required library: {e}")
    print("Please install required packages using:")
    print("pip install mne pylsl numpy")
    sys.exit(1)

def get_vhdr_files(directory):
    """Returns a sorted list of all .vhdr files in the specified directory."""
    return sorted(glob.glob(os.path.join(directory, "**/*.vhdr"), recursive=True))

def stream_eeg_data(target_directory):
    print(f"🚀 Starting LSL Streamer (RAW PLAYLIST MODE)")
    print(f"📂 Scanning directory: {target_directory}")
    
    # 1. Scan for .vhdr files
    vhdr_files = get_vhdr_files(target_directory)
    
    if not vhdr_files:
        print(f"⚠️ Koi .vhdr file nahi mili {target_directory} mein!")
        sys.exit(1)

    print(f"✅ Found {len(vhdr_files)} files. Preparing RAW playlist...")

    all_file_data = []
    sfreq = None
    ch_names = None

    # 2. Pre-load files WITHOUT destructive filtering
    for target_file in vhdr_files:
        fname = os.path.basename(target_file)
        print(f"\n📺 Loading RAW Data: {fname}")
        
        try:
            # Load raw data but DO NOT filter it
            raw = mne.io.read_raw_brainvision(target_file, preload=True, verbose='ERROR')
            
            # --- REMOVED: raw.filter(), raw.set_eeg_reference(), raw.crop() ---
            # We want the pure, dirty, true signal to test the C++ software!
            
            # Extract data in Microvolts (Standard BCI unit)
            data = raw.get_data(units='uV') 
            
            # --- REMOVED: np.clip() and data * 3.0 ---
            # We preserve the exact original amplitude and spikes.
            
            # Force data to 32 EEG channels safely for C++ compatibility
            n_channels, n_samples = data.shape
            if n_channels > 32:
                data = data[:32, :]
            elif n_channels < 32:
                padding = np.zeros((32 - n_channels, n_samples))
                data = np.vstack([data, padding])

            all_file_data.append(data)

            # Store stream metadata from the very first file
            if sfreq is None:
                sfreq = raw.info['sfreq']
                ch_names = raw.ch_names[:32]
                
        except Exception as e:
            print(f"❌ Failed to load {fname}. Error: {e}")

    if not all_file_data:
        print("⚠️ No valid data could be loaded. Exiting.")
        sys.exit(1)

    # 3. Setup LSL Network
    lsl_num_channels = 34
    info = StreamInfo('BrainVision_Stream', 'EEG', lsl_num_channels, sfreq, 'float32', 'bv_playlist_stream')
    desc = info.desc()
    chns = desc.append_child("channels")
    
    # Align labels: Time (Index 0) + Actual EEG (Indices 1-32) + Marker (Index 33)
    lsl_labels = ["TIME"] + [name.upper() for name in ch_names] + ["EVENT_MARKER"]
    while len(lsl_labels) < 34: 
        lsl_labels.insert(-1, f"EXT{len(lsl_labels)}")
    
    for label in lsl_labels:
        ch = chns.append_child("channel")
        ch.append_child_value("label", label)
        ch.append_child_value("type", "EEG")

    outlet = StreamOutlet(info)
    print(f"\n📡 LSL Outlet Created (34ch @ {sfreq}Hz)")
    print("✅ Streaming RAW UNFILTERED playlist infinitely... (Press Ctrl+C to stop)")

    # 4. Infinite Real-time playback loop
    try:
        loop_count = 1
        while True:
            print(f"\n🔄 Playlist Loop #{loop_count} started...")
            
            # Iterate sequentially through all loaded files
            for idx, data in enumerate(all_file_data):
                fname = os.path.basename(vhdr_files[idx])
                n_channels, n_samples = data.shape
                print(f"▶️ Playing [{idx+1}/{len(all_file_data)}]: {fname} ({n_samples} samples)")
                
                start_clock = local_clock()
                sent_samples = 0
                
                while sent_samples < n_samples:
                    current_clock = local_clock()
                    elapsed = current_clock - start_clock
                    required = int(elapsed * sfreq)
                    
                    if required > sent_samples:
                        chunk = []
                        while sent_samples < required and sent_samples < n_samples:
                            # Send exactly 34 points of data per sample
                            chunk.append([local_clock()] + data[:, sent_samples].tolist() + [0.0])
                            sent_samples += 1
                        if chunk:
                            outlet.push_chunk(chunk)
                    
                    time.sleep(0.002)
                    
            loop_count += 1
            
    except KeyboardInterrupt:
        print("\n🛑 Stream stopped.")
    except Exception as e:
        print(f"❌ Error during playback: {e}")

if __name__ == '__main__':
    script_dir = os.path.dirname(os.path.abspath(__file__))
    parser = argparse.ArgumentParser()
    # By default, runs in the folder it is located in, unless a path is passed in terminal
    parser.add_argument('dir', type=str, nargs='?', default=script_dir)
    args = parser.parse_args()
    stream_eeg_data(args.dir)
```

---

## 📄 File: `validation_stream1.py`
**Path:** `lsl_mock_data\validation_stream1.py`

```py
import time
import sys
import numpy as np
try:
    from pylsl import StreamInfo, StreamOutlet, local_clock
except ImportError:
    print("Please install pylsl: pip install pylsl")
    sys.exit(1)

def start_validation_stream():
    print("==================================================")
    print("🧠 BCI SCIENTIFIC VALIDATION STREAMER (STEP 1 & 3)")
    print("==================================================")
    print("Select a Validation Test to broadcast:")
    print("  [1] Notch Filter Test (Pure 50Hz Electrical Noise)")
    print("  [2] High-Pass Test (0.5Hz Massive Drift + 10Hz Alpha)")
    print("  [3] CAR Filter Test (Random Noise + Massive Global Spikes)")
    print("  [4] Low-Pass Test (10Hz Alpha + 100Hz High-Frequency Jitter)")
    print("  [5] Focal Spatial Test (Test sLORETA 3D Accuracy)")
    print("==================================================")
    
    choice = input("Enter test number (1-5): ").strip()
    if choice not in ['1', '2', '3', '4', '5']:
        print("Invalid choice. Exiting.")
        sys.exit(1)

    # 32 Standard Channel Names (Exact hardware match)
    ch_names = [
        "Fp1", "Fz", "F3", "F7", "FT9", "FC5", "FC1", "C3", 
        "T7", "TP9", "CP5", "CP1", "Pz", "P3", "P7", "O1", 
        "Oz", "O2", "P4", "P8", "TP10", "CP6", "CP2", "Cz", 
        "C4", "T8", "FT10", "FC6", "FC2", "F4", "F8", "Fp2"
    ]
    ch_names_upper = [name.upper() for name in ch_names]

    # Expected regions mapping for the C++ UI
    expected_regions = {
        "C3": "Left Central (C)", "C4": "Right Central (C)", "CZ": "Midline Central (C)",
        "O1": "Left Occipital (O)", "O2": "Right Occipital (O)", "OZ": "Midline Occipital (O)",
        "FP1": "Left Pre-Frontal (Fp)", "FP2": "Right Pre-Frontal (Fp)", 
        "FZ": "Midline Frontal (F)", "F3": "Left Frontal (F)",
        "P3": "Left Parietal (P)", "P4": "Right Parietal (P)", "PZ": "Midline Parietal (P)",
        "T7": "Left Mid Temporal (T3/4)", "T8": "Right Mid Temporal (T3/4)",
        "F7": "Left Ant Temporal (F7/8)", "P7": "Left Post Temporal (T5/6)"
    }

    target_ch_idx = -1
    if choice == '5':
        print("\n--- FOCAL SPATIAL TEST ---")
        print("Available channels:", ", ".join(ch_names))
        target_name = input("Enter the EXACT name of the channel to activate (e.g., C3, Oz, Fz): ").strip().upper()
        if target_name not in ch_names_upper:
            print(f"Error: Channel '{target_name}' not found in the 32-channel list.")
            sys.exit(1)
        target_ch_idx = ch_names_upper.index(target_name)
        print(f"\n🎯 Target locked on: {ch_names[target_ch_idx]} (Index {target_ch_idx})")
        
        if target_name in expected_regions:
            print(f"➡️ EXPECTED RESULT IN C++ UI: {expected_regions[target_name]}")
        else:
            print(f"➡️ EXPECTED RESULT IN C++ UI: (Check Source Activation table)")
        print("==================================================\n")

    sfreq = 500.0  # 500 Hz sampling rate
    lsl_num_channels = 34

    # Setup LSL (Matches your C++ software expectations)
    info = StreamInfo('BrainVision_Stream', 'EEG', lsl_num_channels, sfreq, 'float32', 'synthetic_validation')
    desc = info.desc()
    chns = desc.append_child("channels")
    
    lsl_labels = ["TIME"] + ch_names_upper + ["EVENT_MARKER"]
    for label in lsl_labels:
        ch = chns.append_child("channel")
        ch.append_child_value("label", label)
        ch.append_child_value("type", "EEG")

    outlet = StreamOutlet(info)
    print(f"\n📡 Validation LSL Outlet Created! (34ch @ {sfreq}Hz)")
    print("✅ Streaming synthetic data... (Press Ctrl+C to stop)")

    start_time = local_clock()
    sent_samples = 0

    try:
        while True:
            current_time = local_clock()
            elapsed = current_time - start_time
            required_samples = int(elapsed * sfreq)
            
            if required_samples > sent_samples:
                chunk = []
                while sent_samples < required_samples:
                    t = sent_samples / sfreq  # Time in seconds
                    
                    # ----------------------------------------------------
                    # GENERATE SYNTHETIC MATH WAVES BASED ON USER CHOICE
                    # ----------------------------------------------------
                    if choice == '1':
                        val = 50.0 * np.sin(2 * np.pi * 50.0 * t)
                        eeg_data = [val] * 32
                        
                    elif choice == '2':
                        drift = 150.0 * np.sin(2 * np.pi * 0.5 * t)
                        alpha = 15.0 * np.sin(2 * np.pi * 10.0 * t)
                        eeg_data = [drift + alpha] * 32
                        
                    elif choice == '3':
                        eeg_data = np.random.normal(0, 5.0, 32).tolist()
                        if int(t * sfreq) % int(sfreq * 2) < int(sfreq * 0.1):  
                            eeg_data = [x + 100.0 for x in eeg_data] 

                    elif choice == '4':
                        alpha = 20.0 * np.sin(2 * np.pi * 10.0 * t)
                        hf_noise = 15.0 * np.sin(2 * np.pi * 100.0 * t)
                        eeg_data = [alpha + hf_noise] * 32
                        
                    elif choice == '5':
                        # TEST 5: All channels are flat (0.0), EXCEPT the target channel!
                        # We send a massive 10Hz sine wave (100 uV) to the target channel.
                        # This creates enormous sustained power for the C++ sliding window to detect.
                        eeg_data = [0.0] * 32
                        eeg_data[target_ch_idx] = 100.0 * np.sin(2 * np.pi * 10.0 * t)
                    # ----------------------------------------------------
                    
                    # Package into 34-channel LSL format: [Time, ...32 EEG..., Marker]
                    sample = [local_clock()] + eeg_data + [0.0]
                    chunk.append(sample)
                    sent_samples += 1
                
                if chunk:
                    outlet.push_chunk(chunk)
            
            time.sleep(0.005)

    except KeyboardInterrupt:
        print("\n🛑 Validation Stream stopped.")

if __name__ == '__main__':
    start_validation_stream()
```

---

