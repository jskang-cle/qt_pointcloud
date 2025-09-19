// Copyright (C) 2014 Klaralvdalens Datakonsult AB (KDAB).
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlAspectEngine>
#include <Qt3DQuickExtras/qt3dquickwindow.h>

#include "graphics/pointcloudentity.hpp"
#include "graphics/pointcloudloader.hpp"

#include <copick3d/copick3d_api.hpp>

Q_DECLARE_METATYPE(QSharedPointer<copick3d::Frame>)

using namespace Qt3DCore;
using namespace Qt3DRender;
using namespace copick3d::qtgui::graphics;

int main(int argc, char* argv[])
{   
    qputenv("QT3D_RENDERER", "opengl");
    qputenv("QSG_RHI_BACKEND", "opengl");

    qRegisterMetaType<QSharedPointer<copick3d::Frame>>("QSharedPointer<copick3d::Frame>");
    qmlRegisterType<PointCloudEntity>("CoPick3D.Graphics", 1, 0, "PointCloudEntity");
    qmlRegisterType<PointCloudLoader>("CoPick3D.Graphics", 1, 0, "PointCloudLoader");

    QGuiApplication app(argc, argv);

    Qt3DExtras::Quick::Qt3DQuickWindow view;
    view.setSource(QUrl("qrc:/src/main.qml"));
    view.show();

    return app.exec();
}
