struct ICallable_1413AD560
{
    virtual void Slot0();
    virtual bool Invoke(const unsigned long long*&& pValue);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1413AD560
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1413AD560* Get() { return bOnHeap ? (ICallable_1413AD560*)(nStorage & ~1ull) : (ICallable_1413AD560*)this; }

    bool operator()(const unsigned long long* pValue)
    {
        return Get()->Invoke(static_cast<const unsigned long long*&&>(pValue));
    }
};

struct StringView;
struct Context_1413AD620
{
    bool sub_00000001413AD620(const StringView& tHost);   // 0x00000001413AD620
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
// 0x00000001413AD560
int sub_00000001413AD560(Context_1413AD620* pThis, Function_1413AD560* pCallback)
{
    if (!pThis->IsActive())
        return 0;
    unsigned long long nValue = pThis->pfnGetValue ? pThis->pfnGetValue() : 0;
    const unsigned long long* pValue = pThis->pfnGetValue ? &nValue : nullptr;
    if (!(*pCallback)(pValue))
        return 2;
    if (pThis->pPending && !pThis->sub_00000001413AD620(*(const StringView*)pThis->tState))
        return 1;
    return 0;
}
