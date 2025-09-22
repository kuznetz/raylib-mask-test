#pragma once
#include "raylib.h"

class TvShader
{
private:
	static const char* vertexShaderSrc;
	static const char* fragmentShaderSrc;

public:
	Shader shader = { 0 };
	int timeLoc = 0;
	int resolutionLoc = 0;
	
	TvShader() {
	}

	void init() {
		shader = LoadShaderFromMemory(vertexShaderSrc, fragmentShaderSrc);
		// Get shader uniform locations
		timeLoc = GetShaderLocation(shader, "time");
		resolutionLoc = GetShaderLocation(shader, "resolution");
	}

	void setValues(float screenWidth, float screenHeight, float time) {
		float resolution[2] = { screenWidth, screenHeight };
		SetShaderValue(shader, resolutionLoc, resolution, SHADER_UNIFORM_VEC2);
		SetShaderValue(shader, timeLoc, &time, SHADER_UNIFORM_FLOAT);
	}
};

// Vertex shader for 2D rendering
const char* TvShader::vertexShaderSrc =
"#version 330\n"
"in vec3 vertexPosition;\n"
"in vec2 vertexTexCoord;\n"
"in vec4 vertexColor;\n"
"out vec2 fragTexCoord;\n"
"out vec4 fragColor;\n"
"uniform mat4 mvp;\n"
"void main()\n"
"{\n"
"    fragTexCoord = vertexTexCoord;\n"
"    fragColor = vertexColor;\n"
"    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
"}\n";

// Fragment shader with various effects
const char* TvShader::fragmentShaderSrc =
"#version 330\n"
"in vec2 fragTexCoord;\n"
"in vec4 fragColor;\n"
"uniform sampler2D texture0;\n"
"uniform vec4 colDiffuse;\n"
"uniform float time;\n"
"uniform vec2 resolution;\n"
"out vec4 finalColor;\n"
"void main()\n"
"{\n"
"    // Get texture color\n"
"    vec4 texColor = texture(texture0, fragTexCoord);\n"
"    \n"
"    // Create UV coordinates\n"
"    vec2 uv = fragTexCoord;\n"
"    \n"
"    // Example effect 1: Pulsating color\n"
"    float pulse = (sin(time * 2.0) + 1.0) * 0.5;\n"
"    vec3 pulseColor = mix(vec3(1.0, 0.5, 0.0), vec3(0.0, 0.5, 1.0), pulse);\n"
"    \n"
"    // Example effect 2: Wave distortion\n"
"    uv.x += sin(uv.y * 10.0 + time * 2.0) * 0.02;\n"
"    uv.y += cos(uv.x * 10.0 + time * 2.0) * 0.02;\n"
"    \n"
"    // Example effect 3: Vignette\n"
"    vec2 center = vec2(0.5);\n"
"    float vignette = 1.0 - distance(uv, center) * 0.5;\n"
"    vignette = smoothstep(0.0, 1.0, vignette);\n"
"    \n"
"    // Example effect 4: Scan lines\n"
"    float scanLine = sin(uv.y * resolution.y * 0.5 + time * 5.0) * 0.02 + 0.98;\n"
"    \n"
"    // Combine effects\n"
"    vec4 distortedTex = texture(texture0, uv);\n"
"    vec3 finalColorRGB = distortedTex.rgb * pulseColor * vignette * scanLine;\n"
"    \n"
"    finalColor = vec4(finalColorRGB, texColor.a);\n"
"}\n";
