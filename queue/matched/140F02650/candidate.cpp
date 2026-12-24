struct System_14077AAA0;
extern System_14077AAA0* g_0000000141CFAF20;   // 0x0000000141CFAF20
struct RefObject_000000014152B9A0;
extern RefObject_000000014152B9A0* g_0000000141D3AF48;   // 0x0000000141D3AF48
bool sub_0000000140796530(void* pTarget, void* pFirst, void* pSecond, unsigned char nFlag, void* pBuffer);   // 0x0000000140796530

struct Handler_140F02650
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

struct Item_140F02650
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14

    bool IsDirty() const { return (nFlags >> 1) & 1; }
};

struct Context_140F02650
{
    char unk0x00[0x18];
    Item_140F02650** ppItems;               // 0x18
    unsigned int nItemCount;                // 0x20
    char unk0x24[0x38 - 0x24];
    Handler_140F02650* pHandler;            // 0x38
};

struct Owner_140F02650
{
    char unk0x00[0x48];
    Context_140F02650* pContext;            // 0x48
};

// Sends the context's update (through its handler, or the system when it has none) when forced or when an item is
// marked dirty (flag bit 1), then clears every item's dirty mark. False when the send fails.
// 0x0000000140F02650
bool sub_0000000140F02650(Owner_140F02650* pThis, bool bForce)
{
    if (!bForce)
    {
        int nDirty = 0;
        Item_140F02650** ppEnd = pThis->pContext->ppItems + pThis->pContext->nItemCount;
        for (Item_140F02650** pp = pThis->pContext->ppItems; pp != ppEnd; ++pp)
        {
            if (*pp && (*pp)->IsDirty())
                ++nDirty;
        }
        if (!nDirty)
            return true;
    }
    Context_140F02650* pContext = pThis->pContext;
    bool bSent;
    if (pContext->pHandler)
        bSent = pContext->pHandler->Send(pContext, &g_0000000141D3AF48, 0, nullptr);
    else
        bSent = sub_0000000140796530(g_0000000141CFAF20, pContext, &g_0000000141D3AF48, 0, nullptr);
    if (!bSent)
        return false;
    Item_140F02650** ppEnd = pThis->pContext->ppItems + pThis->pContext->nItemCount;
    for (Item_140F02650** pp = pThis->pContext->ppItems; pp != ppEnd; ++pp)
    {
        if (*pp)
            (*pp)->nFlags &= ~2;
    }
    return true;
}
