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