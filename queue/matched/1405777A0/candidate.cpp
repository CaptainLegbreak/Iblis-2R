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

struct InlineArray_1405777A0 : Array_14024D5D0
{
    unsigned int aInline[4];                // 0x18

    InlineArray_1405777A0(InlineArray_1405777A0&& tOther)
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
    InlineArray_1405777A0& operator=(InlineArray_1405777A0&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            Assign(this, &tOther);
        }
        return *this;
    }
    ~InlineArray_1405777A0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp((T&&)tFirst);
    tFirst = (T&&)tSecond;
    tSecond = (T&&)tTemp;
}

struct List_1405777A0
{
    char aUnknown00[0x38];
    InlineArray_1405777A0* pBegin;          // 0x38
    InlineArray_1405777A0* pEnd;            // 0x40
};

// Swaps two of the list's small arrays.
// 0x00000001405777A0
void sub_00000001405777A0(List_1405777A0* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pList->pBegin[nFirst], pList->pBegin[nSecond]);
}
