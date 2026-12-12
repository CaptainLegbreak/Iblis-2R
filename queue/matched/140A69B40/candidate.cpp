struct Control_140A69B40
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

	int sub_0000000140A6F730();   // 0x0000000140A6F730
	int Refresh();
};

// 0x0000000140A69B40
int Control_140A69B40::Refresh()
{
	int nValue = sub_0000000140A6F730();
	SetValue(nValue);
	return nValue;
}
