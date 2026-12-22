struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Element_1401B1CB0
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

struct Array_1401B05F0;
void sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther);   // 0x00000001401B05F0
void sub_00000001401B1CB0(Element_1401B1CB0* pFirst, Element_1401B1CB0* pLast);   // 0x00000001401B1CB0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1401B05F0
{
    Element_1401B1CB0* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    Array_1401B05F0& operator=(const Array_1401B05F0& tOther)
    {
        if (this != &tOther)
        {
            sub_00000001401B1CB0(pData, pData + nCount);
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            sub_00000001401B05F0(this, (Array_1401B05F0*)&tOther);
        }
        return *this;
    }
};

struct Inner_1401B0130
{
    long long aData[0x70 / 8];
};

void sub_00000001408F8A40(Inner_1401B0130* pThis, const Inner_1401B0130* pOther);   // 0x00000001408F8A40

struct Object_1401B0130
{
    int nId;                                // 0x00
    Inner_1401B0130 tInner;                 // 0x08
    Array_1401B05F0 tArray;                 // 0x78
};

// Copy assignment: the id, the inner block, then the array (destroyed, released and copied unless it is the same one).
// 0x00000001401B0130
Object_1401B0130* sub_00000001401B0130(Object_1401B0130* pThis, const Object_1401B0130* pOther)
{
    pThis->nId = pOther->nId;
    sub_00000001408F8A40(&pThis->tInner, &pOther->tInner);
    pThis->tArray = pOther->tArray;
    return pThis;
}
