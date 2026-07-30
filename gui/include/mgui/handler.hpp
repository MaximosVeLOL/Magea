#ifndef __MGUI_HANDLER_H__
#define __MGUI_HANDLER_H__

#include "common.hpp"

namespace MGUI {
	class Widget;

	//A screen is a part of 

	struct HoverState {
		bool cur : 4;
		bool prev : 4;
	};

	class Screen {
	public:
		Widget** mWidgets = nullptr;
		HoverState* mHoverStates = nullptr;
		u8 mWidgetCount = 0;
		bool mMouseOverWidget = false;

		Screen();

		void AddWidget(Widget* pWidget);

		void UpdateAndRender();
	};
}


#endif