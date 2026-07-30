#include <mgui/widget.hpp>
#include <core/renderer.hpp>
#include <mgui/handler.hpp>
#include <mgui/style.hpp>

namespace MGUI {

	bool Widget::uGetMouseHoverBefore() {
		return mParent->mHoverStates[mID].prev;
	}
	bool Widget::uGetMouseHoverCurrent() {
		return mParent->mHoverStates[mID].cur;
	}

	void Widget::uDrawMRect() {
		Render::Rect(mRect, Style::GetColorByID(Style::C_W_OUTLINE));
		if (mBackground.isTexture) {
			Render::Texture(Style::GetTextureByID((Style::TextureID)mBackground.id), mRect);

			return;
		}
		Render::FillRect({static_cast<u16>(mRect.x + 1), static_cast<u16>(mRect.y + 1), static_cast<u16>(mRect.width - 2), static_cast<u16>(mRect.height - 2)}, Style::GetColorByID((Style::ColorID)mBackground.id));
	}

	void Widget::uDrawText(VectorTemplate<u8> pOffset, const char* pFormat, ...) {
		Render::SetColor(Style::GetColorByID(Style::C_W_TEXT));
		Render::Text({ static_cast<u16>(mRect.x + pOffset.x), static_cast<u16>(mRect.y + pOffset.y) }, pFormat);
	}

	void Widget::uDrawRect(RectTemplate<u8, u8> pOffset, Render::Color pColor) {
		Render::Rect({ static_cast<u16>(mRect.x + pOffset.x), static_cast<u16>(mRect.y + pOffset.y), pOffset.width, pOffset.height }, pColor);
	}
	void Widget::uDrawFillRect(RectTemplate<u8, u8> pOffset, GUIStyle pStyle) {
		RRect r = { static_cast<u16>(mRect.x + pOffset.x), static_cast<u16>(mRect.y + pOffset.y), pOffset.width, pOffset.height };
		if (pStyle.isTexture) {
			Render::Texture(Style::GetTextureByID((Style::TextureID)mBackground.id), r);
			return;
		}
		Render::Rect(r, Style::GetColorByID((Style::ColorID)pStyle.id));
	}
}