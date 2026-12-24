// Applies an object's pending range: refreshes the 16-byte range from the object's override when that is accepted,
// lets the right handler run, then tells the listener. Returns what the handler returned; true when the object has no handler id.
struct Range_140FD30A0
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nExtra;    // 0x0C
};
struct Object_140FD30A0
{
    int n00;
    int nKind;                    // 0x04
    char pad08[0x68 - 8];
    Range_140FD30A0 tRange;       // 0x68
    Range_140FD30A0 tOverride;    // 0x78
};
struct Context_140FD30A0;
struct Listener_140FD30A0;
bool sub_0000000140FD1FA0(Object_140FD30A0* pObject, Range_140FD30A0* pOverride);   // 0x0000000140FD1FA0
bool sub_0000000140FD2B60(Context_140FD30A0* pContext, Object_140FD30A0* pObject, Range_140FD30A0* pRange);   // 0x0000000140FD2B60
bool sub_0000000140FD2F30(Context_140FD30A0* pContext, Object_140FD30A0* pObject);   // 0x0000000140FD2F30
void sub_0000000140FF7D50(Listener_140FD30A0* pListener, Object_140FD30A0* pObject);   // 0x0000000140FF7D50

// 0x0000000140FD30A0
bool sub_0000000140FD30A0(Context_140FD30A0* pContext, Listener_140FD30A0* pListener, Object_140FD30A0* pObject)
{
    Range_140FD30A0 tRange = pObject->tRange;
    if (pObject->tOverride.pData && pObject->tOverride.nCount)
    {
        if (!sub_0000000140FD1FA0(pObject, &pObject->tOverride))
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
            bResult = sub_0000000140FD2B60(pContext, pObject, &tRange);
        else
            bResult = sub_0000000140FD2F30(pContext, pObject);
        sub_0000000140FF7D50(pListener, pObject);
    }
    return bResult;
}
