extern const char g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417935F0[];   // 0x00000001417935F0
void sub_00000001402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050

struct Source_140CA0270
{
    alignas(8) char tObject[0xB8];          // 0x00
    void* pFirst;                           // 0xB8
    void* pSecond;                          // 0xC0
    bool bFlag;                             // 0xC8
};

struct Holder_140CA0270
{
    const void* pVTable;                    // 0x00
    alignas(8) char tObject[0xB8];          // 0x08
    void* pFirst;                           // 0xC0
    void* pSecond;                          // 0xC8
    bool bFlag;                             // 0xD0
};

// Builds a holder by moving pFrom into it (base vtable, object, captures, derived vtable).
// 0x0000000140CA0270
Holder_140CA0270* sub_0000000140CA0270(Holder_140CA0270* pThis, Source_140CA0270* pFrom)
{
    pThis->pVTable = g_0000000141717548;
    sub_00000001402A5050(&pThis->tObject, pFrom);
    pThis->pFirst = pFrom->pFirst;
    pThis->pSecond = pFrom->pSecond;
    pFrom->pFirst = nullptr;
    pFrom->pSecond = nullptr;
    pThis->bFlag = pFrom->bFlag;
    pThis->pVTable = g_00000001417935F0;
    return pThis;
}
