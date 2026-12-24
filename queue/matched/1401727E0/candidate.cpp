struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Owner
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

struct Array_140172CA0;
void sub_0000000140172CA0(Array_140172CA0* pThis, Array_140172CA0* pOther);   // 0x0000000140172CA0
void sub_0000000140174360(Owner* pFirst, Owner* pLast);   // 0x0000000140174360
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140172CA0
{
    Owner* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    Array_140172CA0& operator=(const Array_140172CA0& tOther)
    {
        if (this != &tOther)
        {
            sub_0000000140174360(pData, pData + nCount);
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            sub_0000000140172CA0(this, (Array_140172CA0*)&tOther);
        }
        return *this;
    }
};

struct Inner_1401727E0
{
    long long aData[0x70 / 8];
};

void sub_0000000140887650(Inner_1401727E0* pThis, const Inner_1401727E0* pOther);   // 0x0000000140887650

struct Object_1401727E0
{
    int nId;                                // 0x00
    Inner_1401727E0 tInner;                 // 0x08
    Array_140172CA0 tArray;                 // 0x78
};

// Copy assignment: the id, the inner block, then the array (destroyed, released and copied unless it is the same one).
// 0x00000001401727E0
Object_1401727E0* sub_00000001401727E0(Object_1401727E0* pThis, const Object_1401727E0* pOther)
{
    pThis->nId = pOther->nId;
    sub_0000000140887650(&pThis->tInner, &pOther->tInner);
    pThis->tArray = pOther->tArray;
    return pThis;
}
