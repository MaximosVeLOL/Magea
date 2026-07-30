#ifndef __DELAY_H__
#define __DELAY_H__

//When floats are too useful, this is the fix.
#include <core/common.hpp>

template<typename T>
struct Delay {

	u8 delay = 0;
	u8 maxDelay = 0;
	T value = T();
	T maxValue = T(); //Only here for RAM alignment

	void Tick(T pInterupt) {
		if (++delay >= maxDelay) {
			value += pInterupt;
			value = CLAMP(value, 0, maxValue);
			//if (value >= maxValue) {
			//	value = maxValue;
			//}
			delay = 0;
		}
	}
	void Tock() {
		if (--delay == 0 || delay == 255) {
			if (--value == 0 || value == 255) {
				value = 0;
				delay = 0;
				return;
			}
			delay = maxDelay;
		}
	}

	Delay() {};
	Delay(u8 pMaxDelay) : maxDelay(pMaxDelay) {}
};

template<typename T>
Delay<T> DelayCreate(u8 maxDelay, T maxValue) {
	Delay<T> array;
	array.maxDelay = maxDelay;
	array.maxValue = maxValue;
	return array;
}

#endif