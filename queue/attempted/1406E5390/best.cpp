struct TypeKey_1406E5390
{
    TypeKey_1406E5390() {}
    unsigned int nUnknown;                  // 0x00
    unsigned int nId;                       // 0x04
    unsigned long long nUnknown8;           // 0x08
    unsigned long long nUnknown10;          // 0x10
};
struct TypeOps_1406E5390
{
    void* pfnSlot0;                                         // 0x00
    void (*pfnGetType)(TypeKey_1406E5390* pKey);            // 0x08
};
struct Component_1406E5390
{
    char unk0x00[0x18];
    const TypeOps_1406E5390* pOps;          // 0x18
    void* pData;                            // 0x20
};
struct Components_1406E5390
{
    Component_1406E5390* pBegin;            // 0x00
    Component_1406E5390* pEnd;              // 0x08
};
struct Container_1406E5390
{
    Components_1406E5390* pComponents;      // 0x00
};
struct Handler_1406E5390
{
    unsigned int nId;                               // 0x00
    void (*pfnHandle)(Container_1406E5390* pContainer);     // 0x08
};
extern Handler_1406E5390* g_0000000141E29410;   // 0x0000000141E29410
extern unsigned long long g_0000000141E29418;   // 0x0000000141E29418
extern Handler_1406E5390* g_0000000141E293F0;   // 0x0000000141E293F0
extern unsigned long long g_0000000141E293F8;   // 0x0000000141E293F8

template <Handler_1406E5390*& pTable, unsigned long long& nTable>
__forceinline void Dispatch_1406E5390(Container_1406E5390* pContainer)
{
    Components_1406E5390* pComponents = pContainer->pComponents;
    for (unsigned long long i = pComponents->pEnd - pComponents->pBegin; i; --i)
    {
        Component_1406E5390* pComponent = (Component_1406E5390*)((char*)pComponents->pBegin - sizeof(Component_1406E5390) + i * sizeof(Component_1406E5390));
        if (!pComponent->pData)
            continue;
        TypeKey_1406E5390 tKey;
        pComponent->pOps->pfnGetType(&tKey);
        Handler_1406E5390* pFirst = pTable;
        Handler_1406E5390* pLast = pTable + nTable;
        Handler_1406E5390* pHigh = pLast;
        while (pFirst != pHigh)
        {
            Handler_1406E5390* pMid = pFirst + (pHigh - pFirst) / 2;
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
// 0x00000001406E5390
void sub_00000001406E5390(Container_1406E5390* pContainer)
{
    Dispatch_1406E5390<g_0000000141E29410, g_0000000141E29418>(pContainer);
    Dispatch_1406E5390<g_0000000141E293F0, g_0000000141E293F8>(pContainer);
}
