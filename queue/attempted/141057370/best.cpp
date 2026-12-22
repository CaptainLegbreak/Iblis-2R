// Applies an object's pending range: refreshes the 16-byte range from the object's override when that is accepted,
// lets the right handler run, then tells the listener. Returns what the handler returned; true when the object has no handler id.
struct Range_141057370
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nExtra;    // 0x0C
};
struct Object_141057370
{
    int n00;
    int nKind;                    // 0x04
    char pad08[0x68 - 8];
    Range_141057370 tRange;       // 0x68
    Range_141057370 tOverride;    // 0x78
};
struct Context_141057370;
struct Listener_141057370;
bool sub_0000000141056270(Object_141057370* pObject, Range_141057370* pOverride);   // 0x0000000141056270
bool sub_0000000141056E30(Context_141057370* pContext, Object_141057370* pObject, Range_141057370* pRange);   // 0x0000000141056E30
bool sub_0000000141057200(Context_141057370* pContext, Object_141057370* pObject);   // 0x0000000141057200
void sub_000000014107C020(Listener_141057370* pListener, Object_141057370* pObject);   // 0x000000014107C020

// 0x0000000141057370
bool sub_0000000141057370(Context_141057370* pContext, Listener_141057370* pListener, Object_141057370* pObject)
{
    Range_141057370 tRange = pObject->tRange;
    if (pObject->tOverride.pData && pObject->tOverride.nCount)
    {
        if (!sub_0000000141056270(pObject, &pObject->tOverride))
            return false;
        if (!tRange.pData || !tRange.nCount)
        {
            tRange.pData = pObject->tOverride.pData;
            tRange.nCount = pObject->tOverride.nCount;
            tRange.nExtra = pObject->tOverride.nExtra;
        }
    }
    bool bResult = true;
    if (pObject->nKind)
    {
        if (tRange.pData && tRange.nCount)
            bResult = sub_0000000141056E30(pContext, pObject, &tRange);
        else
            bResult = sub_0000000141057200(pContext, pObject);
        sub_000000014107C020(pListener, pObject);
    }
    return bResult;
}
