#version 410 core

layout(location = 0) in vec3 pos;
uniform float angle;

void main() {
    float theta = radians(angle);
    float rotatedX = pos.x*cos(theta) + pos.z*sin(theta);
    float rotatedY = pos.y;
    float rotatedZ = -pos.x*sin(theta) + pos.z*cos(theta);

    float alpha = radians(25.0);
    float FinalX = rotatedX;
    float FinalY = rotatedY*cos(alpha) - rotatedZ*sin(alpha);
    float FinalZ = rotatedY*sin(alpha) + rotatedZ*cos(alpha);

    vec3 FinalPos = vec3(FinalX, FinalY, FinalZ);

    float aspectRatio = 1280.0 / 720.0;
    FinalPos.x /= aspectRatio;


    gl_Position = vec4(FinalPos*0.5, 1.0);
}