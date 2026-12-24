// Destructor of a generated message with two owned sub-messages and a repeated field; the default instance owns
// none.
struct Owned_14119A570
{
    virtual void Destroy(unsigned int nFlags);
};

struct Message_14119CF30
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned long long nCached;             // 0x10
    Owned_14119A570* pFirst;                // 0x18
    char aRepeated[0x18];                   // 0x20
    Owned_14119A570* pSecond;               // 0x38
};

void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
extern Message_14119CF30* g_0000000141D20D48;   // 0x0000000141D20D48
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001416F3200[];   // 0x00000001416F3200
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x000000014119A570
void sub_000000014119A570(Message_14119CF30* pThis)
{
    if (pThis == g_0000000141D20D48)
        pThis->pVtbl = g_00000001416F3200;
    else
    {
        pThis->pVtbl = g_00000001416F3200;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_00000001406B4820((Array_1406B4820*)pThis->aRepeated);
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
