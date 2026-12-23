struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the same small-buffer array, seen through the header view that 0x1407FD010 also uses

struct Element_1407EE6B0
{
    Array_00000001407FD010 tArray;  // 0x00
    char unk0x10[0x40];
};

inline void DestroyArray_1407EE6B0(Array_00000001407FD010* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)(pThis->Data()), 0, nCount);
    }
    sub_00000001407ECC80(pThis);
}

// Destroys the elements between nNewCount and nOldCount when the array shrinks: each element's own array is
// emptied and released.
// 0x00000001407EE6B0
void sub_00000001407EE6B0(Element_1407EE6B0* pData, int nNewCount, unsigned int nOldCount)
{
    unsigned long long nOld = nOldCount;
    long long nDelta = nNewCount - (int)nOldCount;
    if (nDelta < 0)
    {
        for (long long i = nDelta; i; ++i)
        {
            Array_00000001407FD010* pArray = &pData[nOld + i].tArray;
            if (pArray->Data())
            {
                unsigned int nCount = pArray->nHeader & 0x7FFFFFFF;
                sub_00000001407EE620((Slot_1407EE620*)(pArray->Data()), 0, nCount);
            }
            sub_00000001407ECC80(pArray);
        }
    }
}
