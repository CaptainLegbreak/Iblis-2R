void sub_00000001411B3370(void* pTo, const void* pFrom);   // 0x00000001411B3370
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE000[];   // 0x00000001417BE000
struct Source1410FC1E0
{
    unsigned long long nId;
    char tBody[0x38];
    const void* pData;
    unsigned long long nSize;
    char _unk0x50[0x18];
    Payload_14113D830 tTail;
};
struct Event1410FC1E0
{
    void** pVTable;
    unsigned long long nId;
    char tBody[0x38];
    char tData[0x28];
    Payload_14113D830 tTail;
};

// Constructor from the message: copies the id, body, data and tail, then sets the final vtable.
// 0x00000001410FC1E0
Event1410FC1E0* sub_00000001410FC1E0(Event1410FC1E0* pEvent, const Source1410FC1E0* pSource)
// iblis: differs returns this, as constructors do
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    sub_00000001411B3370(pEvent->tBody, pSource->tBody);
    sub_000000014005CDA0(pEvent->tData, pSource->pData, pSource->nSize);
    new (&pEvent->tTail) Payload_14113D830(pSource->tTail);
    pEvent->pVTable = g_00000001417BE000;
    return pEvent;
}
