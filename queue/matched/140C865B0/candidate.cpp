struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Message_140747900;
void sub_0000000140747900(Message_140747900* pMessage);   // 0x0000000140747900

struct Element_140C865B0
{
	char aData[0x40];
};

struct Array_140C865B0
{
	Element_140C865B0* pData;   // 0x00
	long long nCount;           // 0x08
	long long nCapacity;        // 0x10 (negative when the storage is not owned)
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C865B0
void sub_0000000140C865B0(Array_140C865B0* pArray)
{
	for (Element_140C865B0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pElement != pEnd; ++pElement)
		sub_0000000140747900((Message_140747900*)pElement);
	if (pArray->nCapacity >= 0)
	{
		void* pData = pArray->pData;
		sub_0000000140BB4BD0()->Free(pData);
		pArray->pData = nullptr;
	}
}
