#ifndef __SPRITE_H__
#define __SPRITE_H__

//A sprite is a system that contains a texture page full of animation frames,
//And uses another file that shows each animations data

#include <core/common.hpp>
#include <magea/comopt.hpp>

struct Sprite_Animation {
	SIZE_TYPE width = 0, height = 0; //I'm not going to risk anything for ram space
	u8 frameAmount = 0; //Up to 255
	u8 frameDelay = 0; //Up to 255
};

struct Sprite {
	//texture_t

	u8 animIndex = 0;

	u8 frameIndex = 0;
#ifndef CO_O_LOWRAM
	u8 frameIndexMax = 0; //Cached for performance
	u8 frameDelay = 0;
	u8 frameDelayMax = 0; //Cached for perforance
#else
	u8 frameDelay = 0;
#endif


	bool paused : 4;
	bool loop : 4;

	void* texture = nullptr;
	Sprite_Animation* anims = nullptr;
	u16* offsets = nullptr;

	void SetAnimationIndex(u8 pIndex) {
		animIndex = pIndex;
	}

	void SetFrameIndex(u8 pNewFrame) {
		frameDelay = 0;
		frameIndex = pNewFrame;
	}


	void Update() {
#ifdef CO_O_LOWRAM
		if (paused || anims[animIndex].frameDelay == 0) return;

		if (frameDelay++ >= anims[animIndex].frameDelay) {
			frameDelay = 0;
			if (frameIndex++ >= anims[animIndex].frameAmount) {
				if (loop) {
					frameIndex = 0;
					return;
				}
				paused = true;
				--frameIndex;
			}
		}
#else
		if (paused || frameDelayMax == 0) return;

		if (frameDelay++ >= frameDelayMax) {
			frameDelay = 0;
			if (frameIndex++ >= frameIndexMax) {
				if (loop) {
					frameIndex = 0;
					return;
				}
				paused = true;
				--frameIndex;
			}
		}
#endif
	}
};

#endif