#pragma once

#include <Qt3DCore/QEntity>

#include "copick3d/copick3d_api.hpp"

#include "pointcloudgeometry.hpp"
#include "pointcloudrenderer.hpp"
#include "pointcloudmaterial.hpp"

namespace copick3d::qtgui::graphics
{

class PointCloudEntity : public Qt3DCore::QEntity
{
    Q_OBJECT
    Q_PROPERTY(QSharedPointer<copick3d::Frame> frame
        READ frame WRITE setFrame NOTIFY frameChanged)

public:
    explicit PointCloudEntity(Qt3DCore::QNode *parent = nullptr);
    ~PointCloudEntity() override = default;

    QSharedPointer<copick3d::Frame> frame() const;

public Q_SLOTS:
    void setFrame(QSharedPointer<copick3d::Frame> frame);

signals:
    void frameChanged(QSharedPointer<copick3d::Frame> frame);

private:
    PointCloudRenderer *m_renderer = nullptr;
    PointCloudMaterial *m_material = nullptr;
};

} // namespace copick3d::qtgui::graphics