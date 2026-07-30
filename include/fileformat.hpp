#ifndef __FILE_FORMAT_H__
#define __FILE_FORMAT_H__

//#define FILE_FORMAT_BEGIN(name)

#include <core/common.hpp>

struct FileFormatTemplate {
	u16 data;
	u8 data2;
};

struct Data {
	u8 size = 0;
	u8 order = 0;
};

#define FILEFORMAT_DEFINE(name) Data name[] = {
#define FILEFORMAT_ADD(order, size) {order, (u8)sizeof(size)},
#define FILEFORMAT_ADD_STRING(order, size) {order, size},
#define FILEFORMAT_END }

FILEFORMAT_DEFINE(test)
	FILEFORMAT_ADD(0, u16)
	FILEFORMAT_ADD(1, u32)
	FILEFORMAT_ADD_STRING(2, 4)
FILEFORMAT_END;

#endif