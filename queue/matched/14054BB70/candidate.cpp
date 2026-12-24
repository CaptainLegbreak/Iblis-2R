extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Owner_00000001409534A0;
void sub_00000001409534A0(Owner_00000001409534A0* pThis, bool bOff);   // 0x00000001409534A0
void* sub_00000001406DB100();   // 0x00000001406DB100
struct Component_14054BB70
{
    Owner_00000001409534A0* pOwner;         // 0x00
    char pad08[0x28];
};
// EnTT's pool: the sparse pages, then the components.
struct Pool_140548960
{
    void* pVtbl;                            // 0x00
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
    char pad18[0x20];
    Component_14054BB70* pValues;           // 0x38
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(pPagesEnd - pPagesBegin) && pPagesBegin[nPage] && (pPagesBegin[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    unsigned int Index(unsigned int nEntity) const { return pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]; }
    Component_14054BB70* TryGet(unsigned int nEntity) { return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr; }
};
struct Registry_140548960
{
    Pool_140548960& Assure();   // 0x0000000140548960
};
struct EntityList_14054BB70
{
    char pad00[0x10];
    unsigned int* pEntities;                // 0x10
    unsigned long long nCount;              // 0x18
};
struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct SharedList_14054BB70
{
    EntityList_14054BB70* pObject;          // 0x00
    RefCount* pCounts;                      // 0x08
    SharedList_14054BB70(const SharedList_14054BB70& t);
    ~SharedList_14054BB70()
    {
        RefCount* const p = pCounts;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};
// Turns the component's owner off or on for every entity of a list.
// 0x000000014054BB70
void sub_000000014054BB70(SharedList_14054BB70 tList, bool bOff)
{
    void* pRegistry = sub_00000001406DB100();
    EntityList_14054BB70* pList = tList.pObject;
    unsigned int* p = pList->pEntities;
    unsigned int* pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
    {
        unsigned int nEntity = *p;
        Component_14054BB70* pComponent = ((Registry_140548960*)pRegistry)->Assure().TryGet(nEntity);
        if (pComponent && pComponent->pOwner)
            sub_00000001409534A0(pComponent->pOwner, bOff);
    }
}
