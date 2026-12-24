// Erases the slots [nFirst, nLast) of an inline-or-heap array of 0x10-byte shared-reference slots: releases them,
// moves the tail down over the gap and keeps the heap flag in the header.
struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14078C280
{
    char a[0x10];
};

void sub_000000014077D500(void* pData, int nFirst, unsigned int nCount);   // 0x000000014077D500
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

// 0x000000014078C280
void sub_000000014078C280(Array_000000014078BEF0* pArray, unsigned int nFirst, unsigned int nLast)
{
    sub_000000014077D500(pArray->Data(), nFirst, nLast);
    const unsigned int nTail = (pArray->nHeader & 0x7FFFFFFF) - nLast;
    if (nTail)
    {
        Slot_14078C280* pData = (Slot_14078C280*)pArray->Data();
        sub_0000000140776D20((Slot_14078C280*)pArray->Data() + nFirst, pData + nLast, (unsigned long long)nTail * sizeof(Slot_14078C280));
    }
    pArray->nHeader = (nTail + nFirst) | (pArray->nHeader & 0x80000000);
}
