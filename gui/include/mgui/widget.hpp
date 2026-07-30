#ifndef __MGUI_WIDGET_H__
#define __MGUI_WIDGET_H__

#include "common.hpp"

namespace MGUI {

	class Screen;


	class Widget {
	private:
		Screen* mParent = nullptr;
		u8 mID = 0;
	public:

		bool uGetMouseHoverBefore();
		bool uGetMouseHoverCurrent();

		void uDrawMRect();

		void uDrawText(VectorTemplate<u8> pOffset, const char* pFormat, ...);

		void uDrawRect(RectTemplate<u8, u8> pOffset, Render::Color);
		void uDrawFillRect(RectTemplate<u8, u8> pOffset, GUIStyle pStyle);


		//Editable things
		GUIStyle mBackground{false, 1}; //Widget background color ID!

		RRect mRect{ 0 };

		bool mVisible = true;
		bool mDisabled = false;

		//Widget settings
		bool m_sDoHoveringColors = true;

		virtual void PreCache(){}

		//When the mouse hovers over the widget
		virtual void OnMouseHover(){}
		//When the mouse is still hovering over the widget
		virtual void OnMouseHovering(){}
		//When the mouse stops hovering over the widget
		virtual void OnMouseEndHover(){}

		//These all occur when the mouse is over

		//When the mouse clicks it
		virtual void OnMouseClickStart(){}
		//When the mouse click is held
		virtual void OnMouseClickHeld(){}
		//When the mouse click ends
		virtual void OnMouseClickEnd(){}

		//Update every frame
		virtual void Tick() {}

		void Render() {
			if (!mVisible) return;
			OnRender();
		}

		virtual void OnRender() {}

		Widget() {}
		Widget(RRect pRect) : mRect(pRect) {}

		friend class Screen;

	};

}

#endif