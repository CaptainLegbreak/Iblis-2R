struct System_1407EBBC0;
extern System_1407EBBC0* g_0000000141DEA128;   // 0x0000000141DEA128
struct RefObject_00000001415BA140;
extern RefObject_00000001415BA140* g_0000000141E2A1F8;   // 0x0000000141E2A1F8
bool sub_0000000140807650(void* pTarget, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer);   // 0x0000000140807650

struct Handler_140F86980
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool Send(void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer);   // +0x38
};

struct Item_140F86980
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14

    bool IsDirty() const { return (nFlags >> 1) & 1; }
};

struct Context_140F86980
{
    char unk0x00[0x18];
    Item_140F86980** ppItems;               // 0x18
    unsigned int nItemCount;                // 0x20
    char unk0x24[0x38 - 0x24];
    Handler_140F86980* pHandler;            // 0x38
};

struct Owner_140F86980
{
    char unk0x00[0x48];
    Context_140F86980* pContext;            // 0x48
};

// Sends the context's update (through its handler, or the system when it has none) when forced or when an item is
// marked dirty (flag bit 1), then clears every item's dirty mark. False when the send fails.
// 0x0000000140F86980
bool sub_0000000140F86980(Owner_140F86980* pThis, bool bForce)
{
    if (!bForce)
    {
        int nDirty = 0;
        Item_140F86980** ppEnd = pThis->pContext->ppItems + pThis->pContext->nItemCount;
        for (Item_140F86980** pp = pThis->pContext->ppItems; pp != ppEnd; ++pp)
        {
            if (*pp && (*pp)->IsDirty())
                ++nDirty;
        }
        if (!nDirty)
            return true;
    }
    Context_140F86980* pContext = pThis->pContext;
    bool bSent;
    if (pContext->pHandler)
        bSent = pContext->pHandler->Send(pContext, &g_0000000141E2A1F8, 0, nullptr);
    else
        bSent = sub_0000000140807650(g_0000000141DEA128, pContext, &g_0000000141E2A1F8, 0, nullptr);
    if (!bSent)
        return false;
    Item_140F86980** ppEnd = pThis->pContext->ppItems + pThis->pContext->nItemCount;
    for (Item_140F86980** pp = pThis->pContext->ppItems; pp != ppEnd; ++pp)
    {
        if (*pp)
            (*pp)->nFlags &= ~2;
    }
    return true;
}
