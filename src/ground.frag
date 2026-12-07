#version 330 core
out vec4 FragColor;

in vec3 color;
in vec3 worldPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform mat4 cubeInvModel;   // inverse of the cube's model matrix cuse other wise you die
uniform vec3 boxMin;         // cube bounds in the cube's local space like you rlocal grocire store
uniform vec3 boxMax;


bool rayHitsBox(vec3 ro, vec3 rd, float maxT)
{
    vec3 invD = 1.0 / (rd + vec3(1e-8));
    vec3 t0 = (boxMin - ro) * invD;
    vec3 t1 = (boxMax - ro) * invD;
    vec3 tmin = min(t0, t1);
    vec3 tmax = max(t0, t1);
    float tNear = max(max(tmin.x, tmin.y), tmin.z);
    float tFar  = min(min(tmax.x, tmax.y), tmax.z);
    return tFar >= max(tNear, 0.0) && tNear < maxT;
}

void main()
{
    vec3 N = vec3(0.0, 1.0, 0.0); // the ground faces up not down, verry important
    vec3 toLight = lightPos - worldPos;
    float dist = length(toLight);
    vec3 L = toLight / dist;

    // Shadow ray, moved into the cube's local space
    vec3 ro = (cubeInvModel * vec4(worldPos + N * 0.001, 1.0)).xyz;
    vec3 rd = (cubeInvModel * vec4(L, 0.0)).xyz;

    float shadow = rayHitsBox(ro, rd, dist) ? 0.0 : 1.0;
    float diffuse = max(dot(N, L), 0.0);

    vec3 lit = color * (0.25 + diffuse * shadow * lightColor);
    FragColor = vec4(lit, 1.0);
}