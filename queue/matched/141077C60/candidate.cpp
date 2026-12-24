struct Message_000000014112E820
{
    Message_000000014112E820(const Message_000000014112E820& from);   // 0x000000014112E4E0
};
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
extern void* g_00000001416D0A20[];   // 0x00000001416D0A20
struct Source1410FC100
{
    unsigned long long nId;
    char tBody[0x30];
    const void* pData;
    unsigned long long nSize;
    char _unk0x48[0x18];
    Payload_1410B91F0 tTail;
};
struct Event141077C60
{
    void** pVTable;
    unsigned long long nId;
    char tBody[0x30];
    char tData[0x28];
    Payload_1410B91F0 tTail;
};

// Constructor from the message: copies the id, body, data and tail, then sets the final vtable.
// 0x0000000141077C60
Event141077C60* sub_0000000141077C60(Event141077C60* pEvent, const Source1410FC100* pSource)
// iblis: differs returns this, as constructors do
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    new (pEvent->tBody) Message_000000014112E820(*(const Message_000000014112E820*)pSource->tBody);
    sub_000000014005CDB0((String_1400357E0*)pEvent->tData, (const char*)pSource->pData, pSource->nSize);
    new (&pEvent->tTail) Payload_1410B91F0(pSource->tTail);
    pEvent->pVTable = g_00000001416D0A20;
    return pEvent;
}
