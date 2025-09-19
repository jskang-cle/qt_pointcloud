#pragma once

#include <Qt3DRender/qgeometryrenderer.h>

#include "copick3d/copick3d_api.hpp"

namespace copick3d::qtgui::graphics {

class PointCloudRenderer : public Qt3DRender::QGeometryRenderer
{
    Q_OBJECT
    Q_PROPERTY(QSharedPointer<copick3d::Frame> frame
        READ frame WRITE setFrame NOTIFY frameChanged)
public:
    explicit PointCloudRenderer(Qt3DCore::QNode *parent = nullptr);
    ~PointCloudRenderer() override = default;

    QSharedPointer<copick3d::Frame> frame() const;

public Q_SLOTS:
    void setFrame(QSharedPointer<copick3d::Frame> frame);

signals:
    void frameChanged(QSharedPointer<copick3d::Frame> frame);

private:
    // Hide base class methods that don't make sense for point clouds
    void setVertexCount(int vertexCount);
    void setIndexOffset(int indexOffset);
    void setFirstInstance(int firstInstance);
    void setRestartIndexValue(int index);
    void setPrimitiveRestartEnabled(bool enabled);
    void setGeometry(Qt3DCore::QGeometry *geometry);
    void setPrimitiveType(PrimitiveType primitiveType);
};

} // namespace copick3d::qtgui::graphics
