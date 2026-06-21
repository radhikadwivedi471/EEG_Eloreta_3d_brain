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