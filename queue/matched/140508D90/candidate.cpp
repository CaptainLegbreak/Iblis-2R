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

struct InlineArray_140508D90 : Array_140208280
{
    unsigned int aInline[4];                // 0x18

    InlineArray_140508D90(InlineArray_140508D90&& tOther)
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
    InlineArray_140508D90& operator=(InlineArray_140508D90&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            Assign(this, &tOther);
        }
        return *this;
    }
    ~InlineArray_140508D90()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp((T&&)tFirst);
    tFirst = (T&&)tSecond;
    tSecond = (T&&)tTemp;
}

struct List_140508D90
{
    char aUnknown00[0x38];
    InlineArray_140508D90* pBegin;          // 0x38
    InlineArray_140508D90* pEnd;            // 0x40
};

// Swaps two of the list's small arrays.
// 0x0000000140508D90
void sub_0000000140508D90(List_140508D90* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pList->pBegin[nFirst], pList->pBegin[nSecond]);
}
