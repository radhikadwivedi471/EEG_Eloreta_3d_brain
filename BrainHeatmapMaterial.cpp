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