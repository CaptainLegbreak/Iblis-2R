// Applies an object's pending range: refreshes the 16-byte range from the object's override when that is accepted,
// lets the right handler run, then tells the listener. Returns what the handler returned; true when the object has no handler id.
struct Range_140FEDAF0
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nExtra;    // 0x0C
};
struct Object_140FEDAF0
{
    int n00;
    int nKind;                    // 0x04
    char pad08[0x68 - 8];
    Range_140FEDAF0 tRange;       // 0x68
    Range_140FEDAF0 tOverride;    // 0x78
};
struct Context_140FEDAF0;
struct Listener_140FEDAF0;
bool sub_0000000140FF0160(Object_140FEDAF0* pObject, Range_140FEDAF0* pOverride);   // 0x0000000140FF0160
bool sub_0000000140FF0240(Context_140FEDAF0* pContext, Object_140FEDAF0* pObject, Range_140FEDAF0* pRange);   // 0x0000000140FF0240
bool sub_0000000140FF0570(Context_140FEDAF0* pContext, Object_140FEDAF0* pObject);   // 0x0000000140FF0570
void sub_0000000140FF7D50(Listener_140FEDAF0* pListener, Object_140FEDAF0* pObject);   // 0x0000000140FF7D50

// 0x0000000140FEDAF0
bool sub_0000000140FEDAF0(Context_140FEDAF0* pContext, Listener_140FEDAF0* pListener, Object_140FEDAF0* pObject)
{
    Range_140FEDAF0 tRange = pObject->tRange;
    if (pObject->tOverride.pData && pObject->tOverride.nCount)
    {
        if (!sub_0000000140FF0160(pObject, &pObject->tOverride))
            return false;
        if (!tRange.pData || !tRange.nCount)
        {
            tRange.pData = pObject->tOverride.pData;
            tRange.nCount = pObject->tOverride.nCount;
            tRange.nExtra = pObject->tOverride.nExtra;
        }
    }
    bool ok = true;
    if (pObject->nKind)
    {
        if (tRange.pData && tRange.nCount)
            ok = sub_0000000140FF0240(pContext, pObject, &tRange);
        else
            ok = sub_0000000140FF0570(pContext, pObject);
        sub_0000000140FF7D50(pListener, pObject);
    }
    return ok;
}
