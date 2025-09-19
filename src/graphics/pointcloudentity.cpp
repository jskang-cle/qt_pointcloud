#include "pointcloudentity.hpp"

namespace copick3d::qtgui::graphics
{

PointCloudEntity::PointCloudEntity(Qt3DCore::QNode *parent)
    : Qt3DCore::QEntity(parent)
{
    m_renderer = new PointCloudRenderer(this);
    m_material = new PointCloudMaterial(this);

    QObject::connect(m_renderer, &PointCloudRenderer::frameChanged,
                     this, &PointCloudEntity::frameChanged);

    addComponent(m_renderer);
    addComponent(m_material);
}

QSharedPointer<copick3d::Frame> PointCloudEntity::frame() const
{
    return m_renderer->frame();
}

void PointCloudEntity::setFrame(QSharedPointer<copick3d::Frame> frame)
{
    if (m_renderer->frame() == frame)
        return;

    m_renderer->setFrame(frame);
    emit frameChanged(frame);
}

} // namespace copick3d::qtgui::graphics