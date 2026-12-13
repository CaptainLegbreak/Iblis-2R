// Constructs the object from a payload: the base part copies the payload, then the dword at the payload's +0xB8 and
// the byte at +0xBC are copied to +0xC0 and +0xC4.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_000000014175C778[];   // 0x000000014175C778
void sub_00000001402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050

struct Payload_14090E7A0
{
    char pad0[0xB8];
    int nValue;                   // 0xB8
    bool bFlag;                   // 0xBC
};

struct Object_14090E7A0
{
    const void* pVtbl;            // 0x00
    char tBase[0xB8];             // 0x08
    int nValue;                   // 0xC0
    bool bFlag;                   // 0xC4
};

// 0x000000014090E7A0
Object_14090E7A0* sub_000000014090E7A0(Object_14090E7A0* pThis, Payload_14090E7A0* pFrom)
{
    pThis->pVtbl = g_0000000141717548;
    sub_00000001402A5050(pThis->tBase, pFrom);
    pThis->nValue = pFrom->nValue;
    pThis->bFlag = pFrom->bFlag;
    pThis->pVtbl = g_000000014175C778;
    return pThis;
}
