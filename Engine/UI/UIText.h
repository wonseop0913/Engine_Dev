#pragma once
#include "UIRenderable.h"

enum class BULB_API TextAlignmentHorizontal {
	Left,
	Center,
	Right
};

enum class BULB_API TextAlignmentVertical {
	Top,
	Center,
	Bottom
};

class BULB_API UIText : public UIRenderable
{
public:
	UIText();
	~UIText();

	void Init() override;
	void Update() override;

	void LoadXML(XMLElement* uiElem) override;

public:
	void SetText(const string& text) { SetText(Utils::ToWString(text)); }

	void SetText(const wstring& text);

	void SetFont(const string& fontName) { SetFont(Utils::ToWString(fontName)); }

	void SetFont(const wstring& fontName);

	void SetFontSize(float fontSize);
	void SetTextAlignmentHorizontal(TextAlignmentHorizontal alignment) {
		_alignHorizontal = alignment;
		switch (alignment) {
		case TextAlignmentHorizontal::Left:
			_textFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
			break;
		case TextAlignmentHorizontal::Center:
			_textFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
			break;
		case TextAlignmentHorizontal::Right:
			_textFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
			break;
		}
		_isDirty = true;
	}
	void SetTextAlignmentVertical(TextAlignmentVertical alignment) {
		_alignVertical = alignment;
		switch (alignment) {
		case TextAlignmentVertical::Top:
			_textFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
			break;
		case TextAlignmentVertical::Center:
			_textFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
			break;
		case TextAlignmentVertical::Bottom:
			_textFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_FAR);
			break;
		}
		_isDirty = true;
	}
	void SetTextColor(const Bulb::Color& color);

	void SetSize(const Bulb::Vector2 size) { 
		_transform->SetSize(size);
	}

private:
	void BuildDescriptors();
	void BuildResource();
	void RenderTextToTexture();

	void UpdateTextFormat();
	void UpdateTextLayout();
	void UpdateBrush();

private:
	wstring _text = L"Default Text";
	wstring _fontName = L"Malgun Gothic";
	float _fontSize = 24.0f;
	Bulb::Color _textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
	TextAlignmentHorizontal _alignHorizontal = TextAlignmentHorizontal::Center;
	TextAlignmentVertical	_alignVertical = TextAlignmentVertical::Center;

	DWRITE_TEXT_METRICS _metrics;

	ComPtr<IDWriteTextLayout>	_textLayout;
	ComPtr<IDWriteTextFormat>	_textFormat;
	ComPtr<ID2D1SolidColorBrush> _brush;

	ComPtr<ID3D12Resource>		_textTexture;
	ComPtr<ID3D11Resource>		_wrappedResource;
	ComPtr<ID2D1Bitmap1>		_d2dBitmap;

	D3D12_GPU_DESCRIPTOR_HANDLE _srvHandle;

	UINT _textureWidth = 0;
	UINT _textureHeight = 0;
	bool _isTextureDirty = true;
	bool _isDirty = true;
};

