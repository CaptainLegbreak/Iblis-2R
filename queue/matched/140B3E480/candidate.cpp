extern const char g_0000000141778AB8[];   // 0x0000000141778AB8
extern const char g_0000000141778AA0[];   // 0x0000000141778AA0
extern const char g_0000000141778A88[];   // 0x0000000141778A88

struct View_140B3E480
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

bool sub_0000000140B4E1C0(View_140B3E480* pView, void* pData, int nSize);   // 0x0000000140B4E1C0

struct Object_140B3E480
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
// the object's data to 0x140B4E1C0; false for any other kind.
// 0x0000000140B3E480
bool sub_0000000140B3E480(Object_140B3E480* pThis)
{
    unsigned char nKind = pThis->nKind;
    if (nKind == 1)
    {
        View_140B3E480 tView = { g_0000000141778AB8, pThis->pFirst };
        return sub_0000000140B4E1C0(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 2)
    {
        View_140B3E480 tView = { g_0000000141778AA0, pThis->pSecond };
        return sub_0000000140B4E1C0(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 3)
    {
        View_140B3E480 tView = { g_0000000141778A88, pThis->pThird };
        return sub_0000000140B4E1C0(&tView, pThis->pData, pThis->nSize);
    }
    return false;
}
