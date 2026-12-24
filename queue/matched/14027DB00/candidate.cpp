class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14027DB00
{
    unsigned char aData[0x298];
};

void sub_000000014027EA60(Element_14027DB00* pFirst, Element_14027DB00* pLast);   // 0x000000014027EA60

struct Array_14027DB00
{
    unsigned char pad00[0x10];
    Element_14027DB00* pData;       // 0x10
    long long nSize;                // 0x18
    long long nCapacity;            // 0x20
};

// Destroys the elements, then frees and clears the storage unless it is borrowed (negative capacity).
// 0x000000014027DB00
void sub_000000014027DB00(Array_14027DB00* pArray)
{
    sub_000000014027EA60(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        Element_14027DB00* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
