#include "pointcloudmaterial.hpp"

namespace copick3d::qtgui::graphics
{

PointCloudMaterial::PointCloudMaterial(Qt3DCore::QNode *parent)
    : Qt3DRender::QMaterial(parent)
{
    m_shaderProgram = new Qt3DRender::QShaderProgram();
    m_shaderProgram->setVertexShaderCode(
        Qt3DRender::QShaderProgram::loadSource(
            QUrl(QStringLiteral("qrc:/shader/point.vert"))));
    m_shaderProgram->setFragmentShaderCode(
        Qt3DRender::QShaderProgram::loadSource(
            QUrl(QStringLiteral("qrc:/shader/point.frag"))));

    m_pointSizeState = new Qt3DRender::QPointSize();
    m_pointSizeState->setSizeMode(Qt3DRender::QPointSize::Programmable);
    m_pointSizeState->setValue(1.0f);

    m_renderPass = new Qt3DRender::QRenderPass();
    m_renderPass->setShaderProgram(m_shaderProgram);
    m_renderPass->addRenderState(m_pointSizeState);

    m_technique = new Qt3DRender::QTechnique();
    m_technique->graphicsApiFilter()->setApi(Qt3DRender::QGraphicsApiFilter::OpenGL);
    m_technique->graphicsApiFilter()->setMajorVersion(3);
    m_technique->graphicsApiFilter()->setMinorVersion(1);
    m_technique->graphicsApiFilter()->setProfile(Qt3DRender::QGraphicsApiFilter::CoreProfile);
    m_technique->addRenderPass(m_renderPass);

    Qt3DRender::QFilterKey *filterKey = new Qt3DRender::QFilterKey();
    filterKey->setParent(this);
    filterKey->setName(QStringLiteral("renderingStyle"));
    filterKey->setValue(QStringLiteral("forward"));
    m_technique->addFilterKey(filterKey);

    m_effect = new Qt3DRender::QEffect();
    m_effect->addTechnique(m_technique);

    setEffect(m_effect);
}

float PointCloudMaterial::pointSize() const
{
    return m_pointSizeState->value();
}

void PointCloudMaterial::setPointSize(float size)
{
    size = qBound(size, 1.0f, 20.0f);

    if (qFuzzyCompare(m_pointSizeState->value(), size))
        return;

    m_pointSizeState->setValue(size);
    emit pointSizeChanged(size);
}

} // namespace copick3d::qtgui::graphics
