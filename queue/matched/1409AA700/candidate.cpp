struct Object_00000001409AAC90
{
	virtual void Slot0() = 0;
	virtual void Slot1() = 0;
	virtual void Slot2() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4(void* pKey, void* pEntry) = 0;
};

struct Owner_1409AAE80;
void* sub_00000001409AAE80(Owner_1409AAE80* pOwner, unsigned long long nKey, unsigned char nMap);   // 0x00000001409AAE80
void* sub_00000001409AA570(void* pThis, void* pKey, bool bFlag);   // 0x00000001409AA570
Object_00000001409AAC90* sub_00000001409AACC0(void* pThis, bool bFlag);   // 0x00000001409AACC0

// 0x00000001409AA700
void* sub_00000001409AA700(void* pThis, void* pKey, bool bFlag)
{
	char* pFound = (char*)sub_00000001409AAE80((Owner_1409AAE80*)pThis, (unsigned long long)pKey, bFlag);
	if (!pFound)
	{
	char* pEntry = (char*)sub_00000001409AA570(pThis, pKey, bFlag);
	Object_00000001409AAC90* pListener = sub_00000001409AACC0(pThis, bFlag);
	if (pListener)
	{
		pListener->Slot4(pKey, pEntry);
	}
	return pEntry + 0x10;
	}
	return pFound + 0x10;
}
