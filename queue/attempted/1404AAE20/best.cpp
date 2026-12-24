// Appends an element to the deque (eight elements per block), growing the block map when it is full, and constructs
// it from the two values; returns the new element.
struct Element_1404AAE20;

struct Deque_1404AAE20
{
    Element_1404AAE20** ppMap;              // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

void sub_00000001404AB010(Deque_1404AAE20* pThis);   // 0x00000001404AB010
// iblis: differs this caller passes only the deque (rcx); LTCG folded the grow count
Element_1404AAE20* sub_00000001404AB110(Deque_1404AAE20* pThis, unsigned long long nIndex);   // 0x00000001404AB110
void sub_00000001404AB640(Element_1404AAE20* pElement, void* pFirst, void* pSecond);   // 0x00000001404AB640

// 0x00000001404AAE20
Element_1404AAE20* sub_00000001404AAE20(Deque_1404AAE20* pThis, void** ppFirst, void** ppSecond)
{
    if (((pThis->nOffset + pThis->nSize) & 7) == 0 && pThis->nMapSize <= (pThis->nSize + 8) >> 3)
        sub_00000001404AB010(pThis);
    const unsigned long long nIndex = pThis->nOffset + pThis->nSize;
    ++pThis->nSize;
    Element_1404AAE20* pElement = sub_00000001404AB110(pThis, nIndex);
    sub_00000001404AB640(pElement, *ppFirst, *ppSecond);
    return pElement;
}
