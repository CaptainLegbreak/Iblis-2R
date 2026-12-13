struct sub_000000014131F8B0_List
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;

    sub_000000014131F8B0_List() : pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr), pAllocator(nullptr) {}
};

struct sub_000000014131F8B0_Owner
{
    unsigned char aUnknown000[0xB8];
    sub_000000014131F8B0_List list;
    unsigned char aUnknownD8[0x48];
    int nCount;
    unsigned char aUnknown124[0x55];
    unsigned char aTarget[1];
};

void sub_00000001413205C0(void* pTarget, sub_000000014131F8B0_List* pList, int nCount);   // 0x00000001413205C0

// Moves the list out and resets the matching state.
// 0x000000014131F8B0
sub_000000014131F8B0_List* sub_000000014131F8B0(sub_000000014131F8B0_Owner* pOwner, sub_000000014131F8B0_List* pResult)
{
    *pResult = pOwner->list;
    pOwner->list = sub_000000014131F8B0_List();
    sub_00000001413205C0(pOwner->aTarget, &pOwner->list, pOwner->nCount);
    return pResult;
}
