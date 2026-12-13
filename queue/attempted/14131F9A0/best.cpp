struct sub_000000014131F9A0_List
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;

    sub_000000014131F9A0_List() : pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr), pAllocator(nullptr) {}
};

struct sub_000000014131F9A0_Owner
{
    unsigned char aUnknown000[0xB8];
    sub_000000014131F9A0_List list;
    unsigned char aUnknownD8[0x48];
    int nCount;
    unsigned char aUnknown124[0x5C];
    unsigned char aTarget[1];
};

void sub_0000000141320FD0(void* pTarget, sub_000000014131F9A0_List* pList, int nCount);   // 0x0000000141320FD0

// Moves the list out and resets the matching state.
// 0x000000014131F9A0
sub_000000014131F9A0_List* sub_000000014131F9A0(sub_000000014131F9A0_Owner* pOwner, sub_000000014131F9A0_List* pResult)
{
    *pResult = pOwner->list;
    pOwner->list = sub_000000014131F9A0_List();
    sub_0000000141320FD0(pOwner->aTarget, &pOwner->list, pOwner->nCount);
    return pResult;
}
