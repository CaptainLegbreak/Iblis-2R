struct Container_140B30360
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Pair_140B30360
{
    unsigned long long a[2];
};

struct Object_140B30360
{
    Pair_140B30360 tHead;        // 0x00
    void* p10;                   // 0x10
    Container_140B30360 tItems;  // 0x18
};

struct Array_140B302D0;

void sub_0000000140B302D0(Array_140B302D0* pArray, unsigned int nMinCapacity);   // 0x0000000140B302D0
Array_140B302D0* sub_0000000140B305F0(Array_140B302D0* pItems, Array_140B302D0* pFrom);   // 0x0000000140B305F0
Object_140B30360* sub_0000000140B30360(Object_140B30360* pThis, const Object_140B30360* pFrom);   // 0x0000000140B30360

inline void MoveConstruct(Object_140B30360* pThis, Object_140B30360* pFrom)
{
    pThis->tHead = pFrom->tHead;
    pThis->p10 = pFrom->p10;
    pThis->tItems.p0 = pFrom->tItems.p0;
    pThis->tItems.p8 = 0;
    pThis->tItems.p10 = 0;
    sub_0000000140B302D0(reinterpret_cast<Array_140B302D0*>(&pThis->tItems), 0);
    ((Container_140B30360*)sub_0000000140B305F0((Array_140B302D0*)&pThis->tItems, (Array_140B302D0*)&pFrom->tItems));
}

// Moves nCount objects from pFrom into the uninitialised storage at pDest and returns pDest.
// 0x0000000140B307C0
Object_140B30360* sub_0000000140B307C0(Object_140B30360* pDest, Object_140B30360* pFrom, unsigned int nCount)
{
    unsigned long long nSize = nCount;
    if (!nSize)
        return pDest;
    Object_140B30360* pEnd = pDest + nSize;
    Object_140B30360* pResult = sub_0000000140B30360(pDest, pFrom);
    for (Object_140B30360* p = pDest + 1; p < pEnd; ++p)
        MoveConstruct(p, (Object_140B30360*)((char*)p + ((char*)pFrom - (char*)pDest)));
    return pResult;
}
