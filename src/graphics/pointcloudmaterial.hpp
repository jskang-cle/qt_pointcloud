#pragma once

#include <Qt3DRender>

namespace copick3d::qtgui::graphics 
{

class PointCloudMaterial : public Qt3DRender::QMaterial
{
    Q_OBJECT

    Q_PROPERTY(float pointSize READ pointSize WRITE setPointSize NOTIFY pointSizeChanged)

public:
    explicit PointCloudMaterial(Qt3DCore::QNode *parent = nullptr);
    ~PointCloudMaterial() override = default;

    float pointSize() const;
    void setPointSize(float size);

signals:
    void pointSizeChanged(float size);

private:
    Qt3DRender::QEffect *m_effect = nullptr;
    Qt3DRender::QTechnique *m_technique = nullptr;
    Qt3DRender::QRenderPass *m_renderPass = nullptr;
    Qt3DRender::QShaderProgram *m_shaderProgram = nullptr;
    Qt3DRender::QPointSize *m_pointSizeState = nullptr;
};

} // namespace copick3d::qtgui::graphics
