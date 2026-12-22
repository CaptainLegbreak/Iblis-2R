// Erases the slots [nFirst, nLast) of an inline-or-heap array of 0x10-byte shared-reference slots: releases them,
// moves the tail down over the gap and keeps the heap flag in the header.
struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407FD3A0
{
    char a[0x10];
};

void sub_00000001407EE620(void* pData, int nFirst, unsigned int nCount);   // 0x00000001407EE620
void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40

// 0x00000001407FD3A0
void sub_00000001407FD3A0(Array_00000001407FD010* pArray, unsigned int nFirst, unsigned int nLast)
{
    sub_00000001407EE620(pArray->Data(), nFirst, nLast);
    const unsigned int nTail = (pArray->nHeader & 0x7FFFFFFF) - nLast;
    if (nTail)
    {
        Slot_1407FD3A0* pData = (Slot_1407FD3A0*)pArray->Data();
        sub_00000001407E7E40((Slot_1407FD3A0*)pArray->Data() + nFirst, pData + nLast, (unsigned long long)nTail * sizeof(Slot_1407FD3A0));
    }
    pArray->nHeader = (nTail + nFirst) | (pArray->nHeader & 0x80000000);
}
