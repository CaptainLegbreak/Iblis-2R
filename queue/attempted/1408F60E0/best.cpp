// Constructs the object from a payload it takes over: the base part copies the payload, then the pointer at the
// payload's +0xB8 moves into +0xC0 and is cleared in the payload.
extern const char g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_000000014175BE10[];   // 0x000000014175BE10
void sub_00000001402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050

struct Payload_1408F60E0
{
    char pad0[0xB8];
    void* pOwned;                 // 0xB8
};

struct Object_1408F60E0
{
    const void* pVtbl;            // 0x00
    char tBase[0xB8];             // 0x08
    void* pOwned;                 // 0xC0
};

// 0x00000001408F60E0
Object_1408F60E0* sub_00000001408F60E0(Object_1408F60E0* pThis, Payload_1408F60E0* pFrom)
{
    pThis->pVtbl = g_0000000141717B20;
    sub_00000001402A5050(pThis->tBase, pFrom);
    pThis->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    pThis->pVtbl = g_000000014175BE10;
    return pThis;
}
