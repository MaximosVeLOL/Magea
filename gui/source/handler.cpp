#include <mgui/handler.hpp>
#include <mgui/widget.hpp>
#include <mgui/style.hpp>
#include <core/input.hpp>

namespace MGUI {
	void Screen::AddWidget(Widget* pWidget) {
		if (mWidgetCount + 1 >= 20) return;
		pWidget->mParent = this;
		pWidget->mID = mWidgetCount;
		mWidgets[mWidgetCount++] = pWidget;
	}

	void Screen::UpdateAndRender() {
		Render::Clear();
		static u8 prevMouseState = 0;
		mMouseOverWidget = false;
		for (u8 i = 0; i < mWidgetCount;i++) {
			mWidgets[i]->Tick();
			if (Input::gMouseState.x >= mWidgets[i]->mRect.x && Input::gMouseState.x <= mWidgets[i]->mRect.x + mWidgets[i]->mRect.width
				&& Input::gMouseState.y >= mWidgets[i]->mRect.y && Input::gMouseState.y <= mWidgets[i]->mRect.y + mWidgets[i]->mRect.height) {
				mHoverStates[i].cur = true;
				mMouseOverWidget = true;
				HoverState& h = mHoverStates[i];
				if (h.cur) {
					if (h.prev) {
						mWidgets[i]->OnMouseHovering();
						if(mWidgets[i]->m_sDoHoveringColors) mWidgets[i]->mBackground.id = Style::C_W_HIGHLIGHTED;
					}
					else mWidgets[i]->OnMouseHover();
				}
				else {
					mWidgets[i]->OnMouseEndHover();
				}
				if (Input::gMouseState.state == SDL_BUTTON_LEFT) {
					if (mWidgets[i]->m_sDoHoveringColors) mWidgets[i]->mBackground.id = Style::C_W_CLICKED;
					switch (prevMouseState) {
					case 0:
						mWidgets[i]->OnMouseClickStart();
						break;

					case SDL_BUTTON_LEFT:
						mWidgets[i]->OnMouseClickHeld();
						break;

					}
				}
				else if(prevMouseState == SDL_BUTTON_LEFT)
					mWidgets[i]->OnMouseClickEnd();
			}
			else if (mWidgets[i]->m_sDoHoveringColors) mWidgets[i]->mBackground.id = Style::C_W_BACKGROUND;
			mHoverStates[i].prev = mHoverStates[i].cur;

			mWidgets[i]->Render();
		}
		prevMouseState = Input::gMouseState.state;
	}

	Screen::Screen() {
		mWidgets = new Widget * [20];
		mHoverStates = new HoverState[20];
	}
}