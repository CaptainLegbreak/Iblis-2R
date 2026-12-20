struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The engine array: storage it does not own (top bit of the capacity word) is never freed.
struct Array_140D1C640
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10 negative when the storage is borrowed

    __forceinline void Release()   // the destructor, inlined by LTCG
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_0000000140CB9220
{
    char aUnknown00[0x50];
    Array_140D1C640 tFirst;                   // 0x50
    char aUnknown68[0x18];
    Array_140D1C640 tSecond;                   // 0x80
    char aUnknown98[0x1E8 - 0x98];
};

void sub_0000000140D1B2C0(Element_0000000140CB9220* pThis, Element_0000000140CB9220* pOther);   // 0x0000000140D1B2C0
void sub_0000000140D1C4E0(Element_0000000140CB9220* pThis, Element_0000000140CB9220* pOther);   // 0x0000000140D1C4E0

// Swaps two elements through a copy: copy-construct, assign, assign back, then destroy the copy.
// 0x0000000140D1C640
void sub_0000000140D1C640(Element_0000000140CB9220* pLeft, Element_0000000140CB9220* pRight)
{
    Element_0000000140CB9220 tCopy;
    sub_0000000140D1B2C0(&tCopy, pLeft);
    sub_0000000140D1C4E0(pLeft, pRight);
    sub_0000000140D1C4E0(pRight, &tCopy);
    tCopy.tSecond.Release();
    tCopy.tFirst.Release();
}
