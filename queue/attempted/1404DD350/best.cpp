extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Owner_0000000140E80CF0;
void sub_0000000140E80CF0(Owner_0000000140E80CF0* pThis, bool bOff);   // 0x0000000140E80CF0
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Component_1404DD350
{
    Owner_0000000140E80CF0* pOwner;         // 0x00
    char pad08[0x28];
};
// EnTT's pool: the sparse pages, then the components.
struct Pool_1404DA110
{
    void* pVtbl;                            // 0x00
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
    char pad18[0x20];
    Component_1404DD350* pValues;           // 0x38
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(pPagesEnd - pPagesBegin) && pPagesBegin[nPage] && (pPagesBegin[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    unsigned int Index(unsigned int nEntity) const { return pPagesBegin[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]; }
    Component_1404DD350* TryGet(unsigned int nEntity) { return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr; }
};
struct Registry_1404DA110
{
    Pool_1404DA110& Assure();   // 0x00000001404DA110
};
struct EntityList_1404DD350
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
struct SharedList_1404DD350
{
    EntityList_1404DD350* pObject;          // 0x00
    RefCount* pCounts;                      // 0x08
    SharedList_1404DD350(const SharedList_1404DD350& t);
    ~SharedList_1404DD350()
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
// 0x00000001404DD350
void sub_00000001404DD350(SharedList_1404DD350 tList, bool bOff)
{
    void* pRegistry = sub_000000014066B4D0();
    EntityList_1404DD350* pList = tList.pObject;
    unsigned int* p = pList->pEntities;
    unsigned int* pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
    {
        unsigned int nEntity = *p;
        Component_1404DD350* pComponent = ((Registry_1404DA110*)pRegistry)->Assure().TryGet(nEntity);
        if (pComponent && pComponent->pOwner)
            sub_0000000140E80CF0(pComponent->pOwner, bOff);
    }
}
