class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1402C6ED0
{
    unsigned char aData[0x268];
};

void sub_00000001402C7ED0(Element_1402C6ED0* pFirst, Element_1402C6ED0* pLast);   // 0x00000001402C7ED0

struct Array_1402C6ED0
{
    unsigned char pad00[0x10];
    Element_1402C6ED0* pData;       // 0x10
    long long nSize;                // 0x18
    long long nCapacity;            // 0x20
};

// Destroys the elements, then frees and clears the storage unless it is borrowed (negative capacity).
// 0x00000001402C6ED0
void sub_00000001402C6ED0(Array_1402C6ED0* pArray)
{
    sub_00000001402C7ED0(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        Element_1402C6ED0* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
