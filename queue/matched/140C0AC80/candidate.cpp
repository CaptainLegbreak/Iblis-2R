struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Message_1406D7C00;
void sub_00000001406D7C00(Message_1406D7C00* pMessage);   // 0x00000001406D7C00

struct Element_140C0AC80
{
	char aData[0x40];
};

struct Array_140C0AC80
{
	Element_140C0AC80* pData;   // 0x00
	long long nCount;           // 0x08
	long long nCapacity;        // 0x10 (negative when the storage is not owned)
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C0AC80
void sub_0000000140C0AC80(Array_140C0AC80* pArray)
{
	for (Element_140C0AC80* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pElement != pEnd; ++pElement)
		sub_00000001406D7C00((Message_1406D7C00*)pElement);
	if (pArray->nCapacity >= 0)
	{
		void* pData = pArray->pData;
		sub_0000000140B3AC60()->Free(pData);
		pArray->pData = nullptr;
	}
}
