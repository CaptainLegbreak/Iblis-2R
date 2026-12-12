struct Object_0000000140A1D8A0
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

Object_0000000140A1D8A0* sub_0000000140A1D8D0(void* pThis, bool bFlag);   // 0x0000000140A1D8D0

// 0x0000000140A1D8A0
void sub_0000000140A1D8A0(void* pThis, void* pArg, bool bFlag)
{
	Object_0000000140A1D8A0* pObject = sub_0000000140A1D8D0(pThis, bFlag);
	if (pObject)
	{
		pObject->Slot7(pArg);
	}
}
