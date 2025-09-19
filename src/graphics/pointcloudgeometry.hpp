#pragma once

#include <Qt3DExtras>
#include <Qt3DRender>

#include <copick3d/copick3d_api.hpp>

namespace copick3d::qtgui::graphics {

class PointCloudGeometry : public Qt3DCore::QGeometry
{
    Q_OBJECT
    Q_PROPERTY(Qt3DCore::QAttribute *positionAttribute 
        READ positionAttribute CONSTANT)
    Q_PROPERTY(Qt3DCore::QAttribute *normalAttribute
        READ normalAttribute CONSTANT)
    Q_PROPERTY(Qt3DCore::QAttribute *colorAttribute
        READ colorAttribute CONSTANT)
    
    Q_PROPERTY(QSharedPointer<copick3d::Frame> frame
        READ frame WRITE setFrame NOTIFY frameChanged)
    
public:
    explicit PointCloudGeometry(Qt3DCore::QNode *parent = nullptr);
    ~PointCloudGeometry() override = default;

    Qt3DCore::QAttribute *positionAttribute() const;
    Qt3DCore::QAttribute *normalAttribute() const;
    Qt3DCore::QAttribute *colorAttribute() const;

    QSharedPointer<copick3d::Frame> frame() const;

public Q_SLOTS:
    void setFrame(QSharedPointer<copick3d::Frame> frame);

signals:
    void frameChanged(QSharedPointer<copick3d::Frame> frame);

private:
    void updateGeometry();

    Qt3DCore::QAttribute *m_positionAttribute = nullptr;
    Qt3DCore::QAttribute *m_normalAttribute = nullptr;
    Qt3DCore::QAttribute *m_colorAttribute = nullptr;

    Qt3DCore::QBuffer *m_positionBuffer = nullptr;
    Qt3DCore::QBuffer *m_normalBuffer = nullptr;
    Qt3DCore::QBuffer *m_colorBuffer = nullptr;

    QSharedPointer<copick3d::Frame> m_frame = nullptr;
};

} // namespace copick3d::qtgui::graphics
