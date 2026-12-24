struct Control_1409EFE30
{
	virtual void Slot00();
	virtual void Slot08();
	virtual void Slot10();
	virtual void Slot18();
	virtual void Slot20();
	virtual void Slot28();
	virtual void Slot30();
	virtual void Slot38();
	virtual void Slot40();
	virtual void Slot48();
	virtual void Slot50();
	virtual void Slot58();
	virtual void Slot60();
	virtual void Slot68();
	virtual void Slot70();
	virtual void Slot78();
	virtual void SetValue(int nValue);

	int sub_00000001409F5A20();   // 0x00000001409F5A20
	int Refresh();
};

// 0x00000001409EFE30
int Control_1409EFE30::Refresh()
{
	int nValue = sub_00000001409F5A20();
	SetValue(nValue);
	return nValue;
}
