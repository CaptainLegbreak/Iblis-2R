struct sub_000000014131F860_List
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;

    sub_000000014131F860_List() : pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr), pAllocator(nullptr) {}
};

struct sub_000000014131F860_Owner
{
    unsigned char aUnknown000[0xB8];
    sub_000000014131F860_List list;
    unsigned char aUnknownD8[0x48];
    int nCount;
    unsigned char aUnknown124[0x55];
    unsigned char aTarget[1];
};

void sub_0000000141320320(void* pTarget, sub_000000014131F860_List* pList, int nCount);   // 0x0000000141320320

// Moves the list out and resets the matching state.
// 0x000000014131F860
sub_000000014131F860_List* sub_000000014131F860(sub_000000014131F860_Owner* pOwner, sub_000000014131F860_List* pResult)
{
    *pResult = pOwner->list;
    pOwner->list = sub_000000014131F860_List();
    sub_0000000141320320(pOwner->aTarget, &pOwner->list, pOwner->nCount);
    return pResult;
}
