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