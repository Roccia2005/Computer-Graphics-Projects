uniform vec4 uDownlights[DOWNLIGHT_COUNT];
uniform vec3 uCameraPosition;
uniform vec3 uSpecularColor;
uniform float uShininess;
uniform int uLighting;
uniform int uShadingMode;
uniform int uSpecularModel;

vec3 normalizedDirection(vec3 direction)
{
    const float minimumLengthSquared = 1e-12;
    return direction * inversesqrt(max(dot(direction, direction), minimumLengthSquared));
}

vec2 directLight(vec3 normal, vec3 viewDirection, vec3 lightDirection, float strength)
{
    float lambert = max(dot(normal, lightDirection), 0.0);
    if (lambert <= 0.0 || strength <= 0.0)
        return vec2(0.0);

    float alignment;
    if (uSpecularModel == SPECULAR_BLINN_PHONG)
    {
        vec3 halfway = normalizedDirection(lightDirection + viewDirection);
        alignment = dot(normal, halfway);
    }
    else
    {
        vec3 reflected = reflect(-lightDirection, normal);
        alignment = dot(reflected, viewDirection);
    }

    float specular = pow(max(alignment, 0.0), max(uShininess, 1.0));
    return strength * vec2(lambert, specular);
}

void evaluateLighting(vec3 position, vec3 normal, out float lightFactor, out vec3 specularColor)
{
    const float diffuseIntensity = 0.82;
    const float specularIntensity = 0.40;
    const float falloff = 0.07;
    const float outerConeCosine = 0.40;
    const float innerConeCosine = 0.88;
    const vec3 sunDirection = normalize(vec3(-0.45, 0.82, 0.35));
    const float sunIntensity = 0.58;

    vec3 viewDirection = normalizedDirection(uCameraPosition - position);
    vec2 direct = directLight(normal, viewDirection, sunDirection, sunIntensity);

    for (int i = 0; i < uDownlights.length(); ++i)
    {
        vec4 light = uDownlights[i];
        vec3 toLight = light.xyz - position;
        vec3 lightDirection = normalizedDirection(toLight);
        float cone = smoothstep(outerConeCosine, innerConeCosine, lightDirection.y);
        float strength = light.w * cone / (1.0 + falloff * dot(toLight, toLight));
        direct += directLight(normal, viewDirection, lightDirection, strength);
    }

    float skyExposure = clamp(0.5 + 0.5 * normal.y, 0.0, 1.0);
    float ambient = mix(0.23, 0.35, skyExposure);
    lightFactor = ambient + diffuseIntensity * direct.x;
    specularColor = specularIntensity * uSpecularColor * direct.y;
}
