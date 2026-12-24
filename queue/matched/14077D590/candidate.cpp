struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pSlots, int nFirst, int nLast);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the same small-buffer array, seen through the header view that 0x14078BEF0 also uses

struct Element_14077D590
{
    Array_000000014078BEF0 tArray;  // 0x00
    char unk0x10[0x40];
};

inline void DestroyArray_14077D590(Array_000000014078BEF0* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)(pThis->Data()), 0, nCount);
    }
    sub_000000014077BB60(pThis);
}

// Destroys the elements between nNewCount and nOldCount when the array shrinks: each element's own array is
// emptied and released.
// 0x000000014077D590
void sub_000000014077D590(Element_14077D590* pData, int nNewCount, unsigned int nOldCount)
{
    unsigned long long nOld = nOldCount;
    long long nDelta = nNewCount - (int)nOldCount;
    if (nDelta < 0)
    {
        for (long long i = nDelta; i; ++i)
        {
            Array_000000014078BEF0* pArray = &pData[nOld + i].tArray;
            if (pArray->Data())
            {
                unsigned int nCount = pArray->nHeader & 0x7FFFFFFF;
                sub_000000014077D500((Slot_14077D500*)(pArray->Data()), 0, nCount);
            }
            sub_000000014077BB60(pArray);
        }
    }
}
