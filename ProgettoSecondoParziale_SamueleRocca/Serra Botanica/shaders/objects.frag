#version 330 core

in vec2 vUV;
in vec3 vNormal;
in vec3 vWorldPosition;
in vec2 vLocalXZ;
in float vGouraudLightFactor;
in vec3 vGouraudSpecular;
flat in vec3 vInstanceColor;

out vec4 FragColor;

uniform vec3 uObjectColor;
uniform int uInstanced;
uniform float uOpacity;
uniform vec3 uDiffuseColor;
uniform vec2 uFogFlatHalfSize;
uniform vec3 uHorizonFogColor;
uniform int uUseTexture;
uniform int uShowTextures;
uniform sampler2D uDiffuseTexture;
uniform float uAlphaCutoff;
uniform vec2 uUvTiling;

void main()
{
    vec3 normal = normalizedDirection(vNormal);
    if (uLighting != 0 && uShadingMode == SHADING_FLAT)
    {
        vec3 faceNormal = normalizedDirection(cross(dFdx(vWorldPosition), dFdy(vWorldPosition)));
        if (dot(faceNormal, faceNormal) > 0.0)
            normal = dot(faceNormal, normal) < 0.0 ? -faceNormal : faceNormal;
    }

    vec3 objectColor = uInstanced != 0 ? vInstanceColor : uObjectColor;
    vec4 base = vec4(objectColor * uDiffuseColor, 1.0);
    if (uUseTexture != 0)
    {
        vec4 texColor = texture(uDiffuseTexture, vUV * uUvTiling);
        if (texColor.a < uAlphaCutoff) discard;
        if (uShowTextures != 0)
            base.rgb *= texColor.rgb;
        base.a *= texColor.a;
    }

    base.a *= uOpacity;
    if (uLighting == 0)
    {
        FragColor = base;
        return;
    }

    float lightFactor = vGouraudLightFactor;
    vec3 specularColor = vGouraudSpecular;
    if (uShadingMode != SHADING_GOURAUD)
        evaluateLighting(vWorldPosition, normal, lightFactor, specularColor);

    vec3 finalColor = base.rgb * lightFactor + specularColor;
    if (uFogFlatHalfSize.x > 0.0)
    {
        vec2 outside = max(abs(vLocalXZ) - uFogFlatHalfSize, vec2(0.0));
        float distanceFromFlat = length(outside);
        float fog = 0.82 * smoothstep(11.0, 29.0, distanceFromFlat);
        finalColor = mix(finalColor, uHorizonFogColor, fog);
    }

    FragColor = vec4(finalColor, base.a);
}
