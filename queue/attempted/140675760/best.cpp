struct TypeKey_140675760
{
    TypeKey_140675760() {}
    unsigned int nUnknown;                  // 0x00
    unsigned int nId;                       // 0x04
    unsigned long long nUnknown8;           // 0x08
    unsigned long long nUnknown10;          // 0x10
};
struct TypeOps_140675760
{
    void* pfnSlot0;                                         // 0x00
    void (*pfnGetType)(TypeKey_140675760* pKey);            // 0x08
};
struct Component_140675760
{
    char unk0x00[0x18];
    const TypeOps_140675760* pOps;          // 0x18
    void* pData;                            // 0x20
};
struct Components_140675760
{
    Component_140675760* pBegin;            // 0x00
    Component_140675760* pEnd;              // 0x08
};
struct Container_140675760
{
    Components_140675760* pComponents;      // 0x00
};
struct Handler_140675760
{
    unsigned int nId;                               // 0x00
    void (*pfnHandle)(Container_140675760* pContainer);     // 0x08
};
extern Handler_140675760* g_0000000141D3A190;   // 0x0000000141D3A190
extern unsigned long long g_0000000141D3A198;   // 0x0000000141D3A198
extern Handler_140675760* g_0000000141D3A170;   // 0x0000000141D3A170
extern unsigned long long g_0000000141D3A178;   // 0x0000000141D3A178

template <Handler_140675760*& pTable, unsigned long long& nTable>
__forceinline void Dispatch_140675760(Container_140675760* pContainer)
{
    Components_140675760* pComponents = pContainer->pComponents;
    for (unsigned long long i = pComponents->pEnd - pComponents->pBegin; i; --i)
    {
        Component_140675760* pComponent = (Component_140675760*)((char*)pComponents->pBegin - sizeof(Component_140675760) + i * sizeof(Component_140675760));
        if (!pComponent->pData)
            continue;
        TypeKey_140675760 tKey;
        pComponent->pOps->pfnGetType(&tKey);
        Handler_140675760* pFirst = pTable;
        Handler_140675760* pLast = pTable + nTable;
        Handler_140675760* pHigh = pLast;
        while (pFirst != pHigh)
        {
            Handler_140675760* pMid = pFirst + (pHigh - pFirst) / 2;
            if (pMid->nId < tKey.nId)
                pFirst = pMid + 1;
            else
                pHigh = pMid;
        }
        if (pFirst != pLast && !(tKey.nId < pFirst->nId))
            pFirst->pfnHandle(pContainer);
    }
}

// Runs the registered handler for each component's type, last component first, from two sorted handler tables in
// turn (each looked up by binary search on the type id).
// 0x0000000140675760
void sub_0000000140675760(Container_140675760* pContainer)
{
    Dispatch_140675760<g_0000000141D3A190, g_0000000141D3A198>(pContainer);
    Dispatch_140675760<g_0000000141D3A170, g_0000000141D3A178>(pContainer);
}
