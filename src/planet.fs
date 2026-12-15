
// Final Project: Low-Poly Miniature Earth
// Soft colors and geometric shading

uniform mat4 view;
uniform mat4 proj;
uniform float animation_seconds;
uniform bool is_moon;

// Inputs
in vec3 sphere_fs_in;
in vec3 normal_fs_in;
in vec4 pos_fs_in;
in vec4 view_pos_fs_in;

// Output
out vec3 color;

// Procedural terrain
float terrain(vec3 p)
{
    return sin(4.0 * p.x + 1.5 * p.y) *
           cos(3.0 * p.z - 2.0 * p.y) +
           0.3 * sin(5.0 * p.y + p.z);
}

void main()
{
    // Flat triangular surface normals
    vec3 n = normalize(cross(
        dFdx(view_pos_fs_in.xyz),
        dFdy(view_pos_fs_in.xyz)
    ));

    if (dot(n, normal_fs_in) < 0.0)
    {
        n = -n;
    }

    // Convert face normal to planet coordinates
    mat3 inv_vm = inverse(
        mat3(view * model(is_moon, animation_seconds))
    );

    vec3 face = normalize(inv_vm * n);

    vec3 baseColor;

    if (is_moon)
    {
        // Soft yellow-green moon
        baseColor = vec3(0.76, 0.78, 0.32);
    }
    else
    {
        float h = terrain(face);

        if (h > 0.02)
        {
            // Soft green continents
            float g = clamp(
                0.5 + 0.5 * sin(
                    6.0 * face.x + 2.0 * face.z
                ),
                0.0, 1.0
            );

            baseColor = mix(
                vec3(0.64, 0.83, 0.47),
                vec3(0.38, 0.65, 0.28),
                g
            );
        }
        else
        {
            // Soft blue oceans
            float b = clamp(
                0.5 + 0.5 * face.y,
                0.0, 1.0
            );

            baseColor = mix(
                vec3(0.05, 0.34, 0.60),
                vec3(0.28, 0.74, 0.92),
                b
            );
        }
    }

    // Directional lighting
    vec3 light = normalize(
        vec3(-0.55, 0.85, 1.0)
    );

    float diffuse = max(dot(n, light), 0.0);

    // Ambient and diffuse shading
    float brightness = 0.38 + 0.62 * diffuse;

    color = baseColor * brightness;
}

