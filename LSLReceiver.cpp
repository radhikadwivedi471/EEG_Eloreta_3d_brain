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