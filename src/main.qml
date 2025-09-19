// Copyright (C) 2014 Klaralvdalens Datakonsult AB (KDAB).
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

import QtQuick 2.2 as QQ2
//! [0]
import Qt3D.Core 2.0
import Qt3D.Render 2.0
//! [0]
import Qt3D.Input 2.0
import Qt3D.Extras 2.15

import CoPick3D.Graphics 1.0

Entity {
    id: sceneRoot
    //! [1]
    Camera {
        id: camera
        projectionType: CameraLens.PerspectiveProjection
        fieldOfView: 45
        nearPlane : 0.1
        farPlane : 2000.0
        position: Qt.vector3d( 0.0, 0.0, 0.0 )
        upVector: Qt.vector3d( 0.0, -1.0, 0.0 )
        viewCenter: Qt.vector3d( 0.0, 0.0, 500.0 )
    }
    //! [1]
    OrbitCameraController {
        camera: camera
        linearSpeed: 100
    }
    //! [2]
    components: [
        RenderSettings {
            activeFrameGraph: ForwardRenderer {
                clearColor: Qt.rgba(0.1, 0.1, 0.1, 1)
                camera: camera
                showDebugOverlay: true
            }
        },
        // Event Source will be set by the Qt3DQuickWindow
        //! [3]
        InputSettings { }
        //! [3]
    ]
    //! [2]

    PointCloudLoader {
        id: loader
        filePath: "D:/data/copick_images/123_IMG_Texture_8Bit.png"
    }

    PointCloudEntity {
        id: pointcloud
        frame: loader.frame
        objectName: "pointcloud"
    }

    PhongMaterial {
        id: material
    }

    TorusMesh {
        id: torusMesh
        radius: 5
        minorRadius: 1
        rings: 100
        slices: 20
    }

    Transform {
        id: torusTransform
        scale3D: Qt.vector3d(1.5, 1, 0.5)
        rotation: fromAxisAndAngle(Qt.vector3d(1, 0, 0), 45)
        translation: Qt.vector3d(0, 0, 500)
    }

    Entity {
        id: torusEntity
        components: [ torusMesh, material, torusTransform ]
    }
}
