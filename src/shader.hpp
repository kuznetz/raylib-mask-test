#pragma once
#include "raylib.h"

class MaskShader
{
private:
	//static const char* vertexShaderSrc;
	//static const char* fragmentShaderSrc;

public:
	Shader shader = { 0 };
	int resolutionLoc = 0;
	int textureMaskLoc = 0;

	MaskShader() {
	}

	void init() {
		//shader = LoadShaderFromMemory(vertexShaderSrc, fragmentShaderSrc);
		shader = LoadShader("mask_vert.glsl", "mask_frag.glsl");
		// Get shader uniform locations
		resolutionLoc = GetShaderLocation(shader, "resolution");
		textureMaskLoc = GetShaderLocation(shader, "texture1");
	}

	void setMask(const Texture2D &maskTex) {
		SetShaderValueTexture(shader, textureMaskLoc, maskTex);
	}

	void setResolution(float screenWidth, float screenHeight) {
		float resolution[2] = { screenWidth, screenHeight };
		SetShaderValue(shader, resolutionLoc, resolution, SHADER_UNIFORM_VEC2);
	}
};