struct Object_00000001409AAC90
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual void Slot5() = 0;
	virtual void Slot6() = 0;
	virtual void Slot7(void* pArg) = 0;
};

Object_00000001409AAC90* sub_00000001409AACC0(void* pThis, bool bFlag);   // 0x00000001409AACC0

// 0x00000001409AAC90
void sub_00000001409AAC90(void* pThis, void* pArg, bool bFlag)
{
	Object_00000001409AAC90* pObject = sub_00000001409AACC0(pThis, bFlag);
	if (pObject)
	{
		pObject->Slot7(pArg);
	}
}
