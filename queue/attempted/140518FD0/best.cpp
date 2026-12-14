// Appends an element to the deque (eight elements per block), growing the block map when it is full, and constructs
// it from the two values; returns the new element.
struct Element_140518FD0;

struct Deque_140518FD0
{
    Element_140518FD0** ppMap;              // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

void sub_00000001405193A0(Deque_140518FD0* pThis);   // 0x00000001405193A0
// iblis: differs this caller passes only the deque (rcx); LTCG folded the grow count
Element_140518FD0* sub_00000001405194A0(Deque_140518FD0* pThis, unsigned long long nIndex);   // 0x00000001405194A0
void sub_00000001405199D0(Element_140518FD0* pElement, void* pFirst, void* pSecond);   // 0x00000001405199D0

// 0x0000000140518FD0
Element_140518FD0* sub_0000000140518FD0(Deque_140518FD0* pThis, void** ppFirst, void** ppSecond)
{
    if (((pThis->nOffset + pThis->nSize) & 7) == 0 && pThis->nMapSize <= (pThis->nSize + 8) >> 3)
        sub_00000001405193A0(pThis);
    const unsigned long long nIndex = pThis->nOffset + pThis->nSize;
    ++pThis->nSize;
    Element_140518FD0* pElement = sub_00000001405194A0(pThis, nIndex);
    sub_00000001405199D0(pElement, *ppFirst, *ppSecond);
    return pElement;
}
