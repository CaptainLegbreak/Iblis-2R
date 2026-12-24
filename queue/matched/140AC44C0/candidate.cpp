extern const char g_000000014168B830[];   // 0x000000014168B830
extern const char g_000000014168B7E8[];   // 0x000000014168B7E8
extern const char g_000000014168B7D0[];   // 0x000000014168B7D0

struct View_140AC44C0
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

bool sub_0000000140AD4260(View_140AC44C0* pView, void* pData, int nSize);   // 0x0000000140AD4260

struct Object_140AC44C0
{
    char unk0x00[0x79];
    unsigned char nKind;                    // 0x79
    char unk0x7A[0x80 - 0x7A];
    void* pFirst;                           // 0x80
    void* pSecond;                          // 0x88
    void* pThird;                           // 0x90
    char unk0x98[0xA8 - 0x98];
    void* pData;                            // 0xA8
    int nSize;                              // 0xB0
};

// Wraps the target that matches the object's kind (1-3) in a view of the matching type and passes it with
// the object's data to 0x140AD4260; false for any other kind.
// 0x0000000140AC44C0
bool sub_0000000140AC44C0(Object_140AC44C0* pThis)
{
    unsigned char nKind = pThis->nKind;
    if (nKind == 1)
    {
        View_140AC44C0 tView = { g_000000014168B830, pThis->pFirst };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 2)
    {
        View_140AC44C0 tView = { g_000000014168B7E8, pThis->pSecond };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 3)
    {
        View_140AC44C0 tView = { g_000000014168B7D0, pThis->pThird };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    return false;
}
