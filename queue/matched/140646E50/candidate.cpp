struct View_140646E50
{
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual void Slot04();
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	virtual void Slot08();
	virtual void SetVisible(bool bVisible);
	virtual void SetActive(bool bActive);
};

struct Panel_140646E50
{
	char pad000[0x580];
	View_140646E50* pView;   // +0x580
	char pad588[0x2C];
	bool bActive;            // +0x5B4

	void Deactivate();
};

// 0x0000000140646E50
void Panel_140646E50::Deactivate()
{
	bActive = false;
	pView->SetActive(false);
	pView->SetVisible(bActive);
}
