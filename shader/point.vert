#version 150 core

in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;

out vec4 color;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 viewportMatrix;

uniform mat4 mvp;

void main()
{
    color = vertexColor;

    gl_Position = mvp * vec4( vertexPosition, 1.0 );
    // gl_PointSize = max((vertexPosition.z / 800.0) * 500.0 / gl_Position.w, 0.1);

    vec4 viewPos = viewMatrix * modelMatrix * vec4(vertexPosition, 1.0);

    // Reconstruct vertical fov
    float fovy = 2.0 * atan(1.0 / projectionMatrix[1][1]);

    // Extract viewport height in pixels
    float viewportHeight = 2.0 * viewportMatrix[1][1];

    // Desired world size of point
    float worldSize = 0.3;

    // Depth (positive forward)
    float depth = -viewPos.z;

    // Convert world size to pixel size
    float pixelSize = worldSize * (viewportHeight / (2.0 * tan(fovy * 0.5))) / depth;

    gl_PointSize = pixelSize;
}
