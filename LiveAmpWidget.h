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