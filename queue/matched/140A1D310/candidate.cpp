struct Object_0000000140A1D8A0
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4(void* pKey, void* pEntry) = 0;
};

struct Owner_140A1DA90;
void* sub_0000000140A1DA90(Owner_140A1DA90* pOwner, unsigned long long nKey, unsigned char nMap);   // 0x0000000140A1DA90
void* sub_0000000140A1D180(void* pThis, void* pKey, bool bFlag);   // 0x0000000140A1D180
Object_0000000140A1D8A0* sub_0000000140A1D8D0(void* pThis, bool bFlag);   // 0x0000000140A1D8D0

// 0x0000000140A1D310
void* sub_0000000140A1D310(void* pThis, void* pKey, bool bFlag)
{
	char* pFound = (char*)sub_0000000140A1DA90((Owner_140A1DA90*)pThis, (unsigned long long)pKey, bFlag);
	if (!pFound)
	{
	char* pEntry = (char*)sub_0000000140A1D180(pThis, pKey, bFlag);
	Object_0000000140A1D8A0* pListener = sub_0000000140A1D8D0(pThis, bFlag);
	if (pListener)
	{
		pListener->Slot4(pKey, pEntry);
	}
	return pEntry + 0x10;
	}
	return pFound + 0x10;
}
