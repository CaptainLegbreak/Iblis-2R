struct sub_000000014112ECB0_Msg;
sub_000000014112ECB0_Msg* sub_000000014112ECB0(sub_000000014112ECB0_Msg* m, const sub_000000014112ECB0_Msg* pFrom);   // 0x000000014112ECB0
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0990[];   // 0x00000001416D0990
struct Source1410FC1E0
{
    unsigned long long nId;
    char tBody[0x38];
    const void* pData;
    unsigned long long nSize;
    char _unk0x50[0x18];
    Payload_1410B91F0 tTail;
};
struct Event141077D40
{
    void** pVTable;
    unsigned long long nId;
    char tBody[0x38];
    char tData[0x28];
    Payload_1410B91F0 tTail;
};

// Constructor from the message: copies the id, body, data and tail, then sets the final vtable.
// 0x0000000141077D40
Event141077D40* sub_0000000141077D40(Event141077D40* pEvent, const Source1410FC1E0* pSource)
// iblis: differs returns this, as constructors do
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    sub_000000014112ECB0((sub_000000014112ECB0_Msg*)pEvent->tBody, (const sub_000000014112ECB0_Msg*)pSource->tBody);
    sub_000000014005CDB0((String_1400357E0*)pEvent->tData, (const char*)pSource->pData, pSource->nSize);
    new (&pEvent->tTail) Payload_1410B91F0(pSource->tTail);
    pEvent->pVTable = g_00000001416D0990;
    return pEvent;
}
