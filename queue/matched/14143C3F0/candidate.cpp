struct ICallable_14143C3F0
{
    virtual void Slot0();
    virtual bool Invoke(const unsigned long long*&& pValue);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14143C3F0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14143C3F0* Get() { return bOnHeap ? (ICallable_14143C3F0*)(nStorage & ~1ull) : (ICallable_14143C3F0*)this; }

    bool operator()(const unsigned long long* pValue)
    {
        return Get()->Invoke(static_cast<const unsigned long long*&&>(pValue));
    }
};

struct StringView;
struct Context_14143C4B0
{
    bool sub_000000014143C4B0(const StringView& tHost);   // 0x000000014143C4B0
    virtual void Slot0();
    virtual void Slot1();
    virtual int IsActive();                 // +0x10

    char unk0x08[0x08];
    unsigned long long (*pfnGetValue)();    // 0x10
    char tState[0x08];                      // 0x18
    void* pPending;                         // 0x20
};

// Runs the check: 0 when inactive or passed, 2 when the callback rejects the current value (or none when
// there is no getter), 1 when the pending state fails.
// 0x000000014143C3F0
int sub_000000014143C3F0(Context_14143C4B0* pThis, Function_14143C3F0* pCallback)
{
    if (!pThis->IsActive())
        return 0;
    unsigned long long nValue = pThis->pfnGetValue ? pThis->pfnGetValue() : 0;
    const unsigned long long* pValue = pThis->pfnGetValue ? &nValue : nullptr;
    if (!(*pCallback)(pValue))
        return 2;
    if (pThis->pPending && !pThis->sub_000000014143C4B0(*(const StringView*)pThis->tState))
        return 1;
    return 0;
}
