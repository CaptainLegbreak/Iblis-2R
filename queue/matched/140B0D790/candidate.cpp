struct Slot_0000000140B0D790
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual void Slot5() = 0;
	virtual bool Slot6() = 0;
};

struct Owner_0000000140B0D790
{
	void* pVtbl;                                  // +0x00
	Slot_0000000140B0D790* pSlots[4];             // +0x08
};

// 0x0000000140B0D790
bool sub_0000000140B0D790(Owner_0000000140B0D790* pOwner, void* pUnused, int nIndex)
{
	if ((unsigned int)nIndex <= 3)
	{
		Slot_0000000140B0D790* pSlot = pOwner->pSlots[nIndex];
		if (pSlot && pSlot->Slot6())
		{
			return true;
		}
	}
	return false;
}
