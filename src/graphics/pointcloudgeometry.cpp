#include "pointcloudgeometry.hpp"

namespace copick3d::qtgui::graphics
{

PointCloudGeometry::PointCloudGeometry(Qt3DCore::QNode *parent)
    : Qt3DCore::QGeometry(parent)
    , m_positionAttribute(new Qt3DCore::QAttribute(this))
    , m_normalAttribute(new Qt3DCore::QAttribute(this))
    , m_colorAttribute(new Qt3DCore::QAttribute(this))
    , m_positionBuffer(new Qt3DCore::QBuffer(this))
    , m_normalBuffer(new Qt3DCore::QBuffer(this))
    , m_colorBuffer(new Qt3DCore::QBuffer(this))
{
    // Setup position attribute
    m_positionAttribute->setName(Qt3DCore::QAttribute::defaultPositionAttributeName());
    m_positionAttribute->setVertexBaseType(Qt3DCore::QAttribute::Float);
    m_positionAttribute->setVertexSize(3);
    m_positionAttribute->setAttributeType(Qt3DCore::QAttribute::VertexAttribute);
    m_positionAttribute->setBuffer(m_positionBuffer);
    m_positionAttribute->setByteOffset(0);
    m_positionAttribute->setByteStride(12);
    m_positionAttribute->setCount(0); // Initially no points
    addAttribute(m_positionAttribute);

    // Setup normal attribute
    m_normalAttribute->setName(Qt3DCore::QAttribute::defaultNormalAttributeName());
    m_normalAttribute->setVertexBaseType(Qt3DCore::QAttribute::Float);
    m_normalAttribute->setVertexSize(3);
    m_normalAttribute->setAttributeType(Qt3DCore::QAttribute::VertexAttribute);
    m_normalAttribute->setBuffer(m_normalBuffer);
    m_normalAttribute->setByteOffset(0);
    m_normalAttribute->setByteStride(12);
    m_normalAttribute->setCount(0); // Initially no normals
    addAttribute(m_normalAttribute);

    // Setup color attribute
    m_colorAttribute->setName(Qt3DCore::QAttribute::defaultColorAttributeName());
    m_colorAttribute->setVertexBaseType(Qt3DCore::QAttribute::Float);
    m_colorAttribute->setVertexSize(3);
    m_colorAttribute->setAttributeType(Qt3DCore::QAttribute::VertexAttribute);
    m_colorAttribute->setBuffer(m_colorBuffer);
    m_colorAttribute->setByteOffset(0);
    m_colorAttribute->setByteStride(12);
    m_colorAttribute->setCount(0); // Initially no colors
    addAttribute(m_colorAttribute);
}

void PointCloudGeometry::setFrame(QSharedPointer<copick3d::Frame> frame)
{
    if (m_frame == frame)
        return;

    m_frame = frame;
    emit frameChanged(frame);

    updateGeometry();
}

void PointCloudGeometry::updateGeometry()
{
    if (!m_frame)
        return;

    auto pointCloud = m_frame->GetPointCloud();
    if (!pointCloud)
        return;

    const size_t pointCount = pointCloud->Points().Size();

    // Update position buffer
    QByteArray positionData(reinterpret_cast<const char*>(pointCloud->Points().Data()),
                            static_cast<int>(pointCount * 3 * sizeof(float)));
    m_positionBuffer->setData(positionData);
    m_positionAttribute->setCount(static_cast<uint>(pointCount));

    // Update normal buffer if normals are available
    if (pointCloud->Normals())
    {
        QByteArray normalData(reinterpret_cast<const char*>(pointCloud->Normals().Data()),
                              static_cast<int>(pointCount * 3 * sizeof(float)));
        m_normalBuffer->setData(normalData);
        m_normalAttribute->setCount(static_cast<uint>(pointCount));
    }
    else
    {
        m_normalBuffer->setData(QByteArray());
        m_normalAttribute->setCount(0);
    }

    // Update color buffer if colors are available
    if (pointCloud->Colors())
    {
        QByteArray colorData(reinterpret_cast<const char*>(pointCloud->Colors().Data()),
                             static_cast<int>(pointCount * 3 * sizeof(float)));
        m_colorBuffer->setData(colorData);
        m_colorAttribute->setCount(static_cast<uint>(pointCount));
    }
    else
    {
        m_colorBuffer->setData(QByteArray());
        m_colorAttribute->setCount(0);
    }
}

QSharedPointer<copick3d::Frame> PointCloudGeometry::frame() const
{
    return m_frame;
}

Qt3DCore::QAttribute* PointCloudGeometry::positionAttribute() const
{
    return m_positionAttribute;
}

Qt3DCore::QAttribute* PointCloudGeometry::normalAttribute() const
{
    return m_normalAttribute;
}

Qt3DCore::QAttribute* PointCloudGeometry::colorAttribute() const
{
    return m_colorAttribute;
}

} // namespace copick3d::qtgui::graphics
