#ifndef __PARTICLES_H__
#define __PARTICLES_H__

#include <core/vector.hpp>
#include <core/common.hpp>

struct BasicTransform {
	vector position = {0};
	VectorTemplate<u8> velocity = { 0 };
	DECIMAL_TYPE rotation = 0.0f;
};

class Particle {
public:
	BasicTransform mTransform;
	u8 mGroupID = 0;
	void* mTexture = nullptr;
};

#endif