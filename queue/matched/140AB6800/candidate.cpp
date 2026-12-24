struct Container_140AB63A0
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Pair_140AB63A0
{
    unsigned long long a[2];
};

struct Object_140AB63A0
{
    Pair_140AB63A0 tHead;        // 0x00
    void* p10;                   // 0x10
    Container_140AB63A0 tItems;  // 0x18
};

struct Array_140AB6310;

void sub_0000000140AB6310(Array_140AB6310* pArray, unsigned int nMinCapacity);   // 0x0000000140AB6310
Array_140AB6310* sub_0000000140AB6630(Array_140AB6310* pItems, Array_140AB6310* pFrom);   // 0x0000000140AB6630
Object_140AB63A0* sub_0000000140AB63A0(Object_140AB63A0* pThis, const Object_140AB63A0* pFrom);   // 0x0000000140AB63A0

inline void MoveConstruct(Object_140AB63A0* pThis, Object_140AB63A0* pFrom)
{
    pThis->tHead = pFrom->tHead;
    pThis->p10 = pFrom->p10;
    pThis->tItems.p0 = pFrom->tItems.p0;
    pThis->tItems.p8 = 0;
    pThis->tItems.p10 = 0;
    sub_0000000140AB6310(reinterpret_cast<Array_140AB6310*>(&pThis->tItems), 0);
    ((Container_140AB63A0*)sub_0000000140AB6630((Array_140AB6310*)&pThis->tItems, (Array_140AB6310*)&pFrom->tItems));
}

// Moves nCount objects from pFrom into the uninitialised storage at pDest and returns pDest.
// 0x0000000140AB6800
Object_140AB63A0* sub_0000000140AB6800(Object_140AB63A0* pDest, Object_140AB63A0* pFrom, unsigned int nCount)
{
    unsigned long long nSize = nCount;
    if (!nSize)
        return pDest;
    Object_140AB63A0* pEnd = pDest + nSize;
    Object_140AB63A0* pResult = sub_0000000140AB63A0(pDest, pFrom);
    for (Object_140AB63A0* p = pDest + 1; p < pEnd; ++p)
        MoveConstruct(p, (Object_140AB63A0*)((char*)p + ((char*)pFrom - (char*)pDest)));
    return pResult;
}
