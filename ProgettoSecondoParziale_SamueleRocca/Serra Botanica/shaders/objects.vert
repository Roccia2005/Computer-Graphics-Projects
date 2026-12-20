#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec2 aTexCoord;
layout(location = 4) in mat4 aInstanceModel;
layout(location = 8) in vec4 aInstanceColor;

uniform mat4 uModel;
uniform int uInstanced;
uniform mat4 uView;
uniform mat4 uProjection;

out vec2 vUV;
out vec3 vNormal;
out vec3 vWorldPosition;
out vec2 vLocalXZ;
out float vGouraudLightFactor;
out vec3 vGouraudSpecular;
flat out vec3 vInstanceColor;

void main()
{
    mat4 model = uModel;
    vInstanceColor = vec3(1.0);
    if (uInstanced != 0)
    {
        model = aInstanceModel;
        vInstanceColor = aInstanceColor.rgb;
    }
    vec4 world = model * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * world;
    vWorldPosition = world.xyz;
    vLocalXZ = aPosition.xz;
    vUV = aTexCoord;

    mat3 normalMatrix = transpose(inverse(mat3(model)));
    vNormal = normalizedDirection(normalMatrix * aNormal);

    vGouraudLightFactor = 1.0;
    vGouraudSpecular = vec3(0.0);
    if (uLighting != 0 && uShadingMode == SHADING_GOURAUD)
        evaluateLighting(vWorldPosition, vNormal, vGouraudLightFactor, vGouraudSpecular);
}
