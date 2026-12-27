#pragma once
#include "UIRenderable.h"

class BULB_API UIPanel :  public UIRenderable
{
	friend class Bulb::UIManager;
public:
	UIPanel();
	virtual ~UIPanel();

	void LoadXML(XMLElement* uiElem) override;
};

