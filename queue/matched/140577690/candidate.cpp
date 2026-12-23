struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_14024D5D0
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline values are used
};
void Assign(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct InlineArray_140577690 : Array_14024D5D0
{
    unsigned int aInline[4];                // 0x18

    InlineArray_140577690(InlineArray_140577690&& tOther)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000004;
        Assign(this, &tOther);
    }
    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
    InlineArray_140577690& operator=(InlineArray_140577690&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            Assign(this, &tOther);
        }
        return *this;
    }
    ~InlineArray_140577690()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct List_140577690
{
    char aUnknown00[0x38];
    InlineArray_140577690* pBegin;          // 0x38
    InlineArray_140577690* pEnd;            // 0x40

    void PopBack()
    {
        pEnd[-1].Free();
        --pEnd;
    }
};

// Removes one of the list's small arrays by moving the last one into its place.
// 0x0000000140577690
void sub_0000000140577690(List_140577690* pList, unsigned long long nIndex)
{
    InlineArray_140577690 tLast((InlineArray_140577690&&)pList->pEnd[-1]);
    pList->pBegin[nIndex] = (InlineArray_140577690&&)tLast;
    pList->PopBack();
}
