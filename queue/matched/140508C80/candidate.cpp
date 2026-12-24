struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140208280
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline values are used
};
void Assign(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct InlineArray_140508C80 : Array_140208280
{
    unsigned int aInline[4];                // 0x18

    InlineArray_140508C80(InlineArray_140508C80&& tOther)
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
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
    InlineArray_140508C80& operator=(InlineArray_140508C80&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            Assign(this, &tOther);
        }
        return *this;
    }
    ~InlineArray_140508C80()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct List_140508C80
{
    char aUnknown00[0x38];
    InlineArray_140508C80* pBegin;          // 0x38
    InlineArray_140508C80* pEnd;            // 0x40

    void PopBack()
    {
        pEnd[-1].Free();
        --pEnd;
    }
};

// Removes one of the list's small arrays by moving the last one into its place.
// 0x0000000140508C80
void sub_0000000140508C80(List_140508C80* pList, unsigned long long nIndex)
{
    InlineArray_140508C80 tLast((InlineArray_140508C80&&)pList->pEnd[-1]);
    pList->pBegin[nIndex] = (InlineArray_140508C80&&)tLast;
    pList->PopBack();
}
