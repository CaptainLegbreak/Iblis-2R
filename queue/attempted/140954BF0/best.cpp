// Move constructor: copies the payload from the source, takes over its owned pointer and leaves the source without it.
struct Source_140954BF0
{
    char unk0x00[0xB8];
    void* pOwned;   // 0xB8
};
struct Target_140954BF0
{
    const void* pVtbl;   // 0x00
    char payload[0xB8];   // 0x08
    void* pOwned;   // 0xC0
};
extern char g_0000000141717548[];   // 0x0000000141717548
extern char g_000000014175E340[];   // 0x000000014175E340
void sub_00000001402A5050(void* pPayload, Source_140954BF0* pSource);   // 0x00000001402A5050

// 0x0000000140954BF0
Target_140954BF0* sub_0000000140954BF0(Target_140954BF0* pThis, Source_140954BF0* pSource)
{
    pThis->pVtbl = g_0000000141717548;
    sub_00000001402A5050(pThis->payload, pSource);
    pThis->pOwned = pSource->pOwned;
    pSource->pOwned = 0;
    pThis->pVtbl = g_000000014175E340;
    return pThis;
}
