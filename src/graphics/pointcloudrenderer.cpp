#include "pointcloudrenderer.hpp"

#include "pointcloudgeometry.hpp"

namespace copick3d::qtgui::graphics
{

PointCloudRenderer::PointCloudRenderer(Qt3DCore::QNode *parent)
    : Qt3DRender::QGeometryRenderer(parent)
{
    PointCloudGeometry *geometry = new PointCloudGeometry(this);
    QObject::connect(geometry, &PointCloudGeometry::frameChanged,
                     this, &PointCloudRenderer::frameChanged);
    Qt3DRender::QGeometryRenderer::setGeometry(geometry);
    Qt3DRender::QGeometryRenderer::setPrimitiveType(Qt3DRender::QGeometryRenderer::Points);
}

QSharedPointer<copick3d::Frame> PointCloudRenderer::frame() const
{
    PointCloudGeometry *geometry = qobject_cast<PointCloudGeometry *>(this->geometry());
    if (geometry)
        return geometry->frame();
    return nullptr;
}

void PointCloudRenderer::setFrame(QSharedPointer<copick3d::Frame> frame)
{
    PointCloudGeometry *geometry = qobject_cast<PointCloudGeometry *>(this->geometry());
    if (geometry)
        geometry->setFrame(frame);
}

} // namespace copick3d::qtgui::graphics
