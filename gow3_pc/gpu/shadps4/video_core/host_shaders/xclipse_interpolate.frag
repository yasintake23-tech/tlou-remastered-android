// SPDX-License-Identifier: GPL-2.0-or-later
#version 450
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
layout(binding=0) uniform sampler2D currentFrame;
layout(binding=1) uniform sampler2D previousFrame;
float difference(vec3 a, vec3 b) {
    return dot(abs(a-b),vec3(0.299,0.587,0.114));
}
void main() {
    vec3 c=texture(currentFrame,uv).rgb;
    vec3 p=texture(previousFrame,uv).rgb;
    float best=difference(c,p);
    vec3 result=(c+p)*0.5;
    // Lightweight bidirectional local matching, not an optical-flow network.
    // Samples on either side of the midpoint estimate small screen motion.
    vec2 stepUV=2.0/vec2(textureSize(currentFrame,0));
    const vec2 offsets[4]=vec2[4](vec2(1,0),vec2(-1,0),vec2(0,1),vec2(0,-1));
    for(int i=0;i<4 && best>0.025;++i) {
        vec2 d=offsets[i]*stepUV;
        vec3 a=texture(previousFrame,uv-d).rgb;
        vec3 b=texture(currentFrame,uv+d).rgb;
        float cost=difference(a,b)+0.012;
        if(cost<best) {best=cost;result=(a+b)*0.5;}
    }
    // Large motion, occlusion or cuts: prefer current pixels to strong ghosts.
    // Preserve sharp edges on disocclusions; avoid blending unrelated pixels.
    color=vec4(mix(result,c,smoothstep(0.065,0.18,best)),1.0);
}
