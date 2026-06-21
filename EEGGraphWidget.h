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