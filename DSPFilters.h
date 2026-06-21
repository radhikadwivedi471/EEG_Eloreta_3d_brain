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