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