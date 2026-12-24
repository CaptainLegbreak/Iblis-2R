// Fills the event header (kind 0x80 with the object's id), then offers the event to the handler object and,
// failing that, to the callback; returns the first non-zero answer, or 0.

void sub_0000000140D32970(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140D32970

struct Handler_0000000140D2B730
{
    virtual void Slot0();
    virtual int Handle(void* pEvent);
};

typedef int (*Callback_0000000140D2B730)(void* pContext, void* pEvent);

struct Context_0000000140D2B730
{
    char pad00[0xD4];
    int nId;                               // 0xD4
    char padD8[0x50];
};

struct Object_0000000140D2B730
{
    char pad000[0x38];
    Context_0000000140D2B730 tContext;     // 0x38
    Callback_0000000140D2B730 pfnCallback; // 0x160
    char pad168[0x78];
    Handler_0000000140D2B730* pHandler;    // 0x1E0
};

// 0x0000000140D2B730
int sub_0000000140D2B730(Object_0000000140D2B730* pObject, void* pEvent)
{
    sub_0000000140D32970(pEvent, 0, 0x80, pObject->tContext.nId);
    int nResult;
    if (pObject->pHandler && (nResult = pObject->pHandler->Handle(pEvent)) != 0)
        return nResult;
    if (pObject->pfnCallback && (nResult = pObject->pfnCallback(&pObject->tContext, pEvent)) != 0)
        return nResult;
    return 0;
}
