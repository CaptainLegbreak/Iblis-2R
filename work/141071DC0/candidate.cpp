// Applies an object's pending range: refreshes the 16-byte range from the object's override when that is accepted,
// lets the right handler run, then tells the listener. Returns what the handler returned; true when the object has no handler id.
struct Range_141071DC0
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nExtra;    // 0x0C
};
struct Object_141071DC0
{
    int n00;
    int nKind;                    // 0x04
    char pad08[0x68 - 8];
    Range_141071DC0 tRange;       // 0x68
    Range_141071DC0 tOverride;    // 0x78
};
struct Context_141071DC0;
struct Listener_141071DC0;
bool sub_0000000141074430(Object_141071DC0* pObject, Range_141071DC0* pOverride);   // 0x0000000141074430
bool sub_0000000141074510(Context_141071DC0* pContext, Object_141071DC0* pObject, Range_141071DC0* pRange);   // 0x0000000141074510
bool sub_0000000141074840(Context_141071DC0* pContext, Object_141071DC0* pObject);   // 0x0000000141074840
void sub_000000014107C020(Listener_141071DC0* pListener, Object_141071DC0* pObject);   // 0x000000014107C020

// 0x0000000141071DC0
bool sub_0000000141071DC0(Context_141071DC0* pContext, Listener_141071DC0* pListener, Object_141071DC0* pObject)
{
    Range_141071DC0 tRange = pObject->tRange;
    if (pObject->tOverride.pData && pObject->tOverride.nCount)
    {
        if (!sub_0000000141074430(pObject, &pObject->tOverride))
            return false;
        if (!tRange.pData || !tRange.nCount)
        {
            tRange.pData = pObject->tOverride.pData;
            tRange.nCount = pObject->tOverride.nCount;
            tRange.nExtra = pObject->tOverride.nExtra;
        }
    }
    bool b = true;
    if (pObject->nKind)
    {
        if (tRange.pData && tRange.nCount)
            b = sub_0000000141074510(pContext, pObject, &tRange);
        else
            b = sub_0000000141074840(pContext, pObject);
        bool bResult = b;
        sub_000000014107C020(pListener, pObject);
        return bResult;
    }
    return b;
}
