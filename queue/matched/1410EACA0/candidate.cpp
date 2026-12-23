extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD4D0[];   // 0x00000001417BD4D0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_1410EACA0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    unsigned short nShort;                  // 0x10
    unsigned char nByte;                    // 0x12
    char unk0x13[0x18 - 0x13];
    unsigned long long aText[5];            // 0x18  string: data 0x18, length 0x20
    int nArg;                               // 0x40
    char unk0x44[0x48 - 0x44];
    void* pExtra;                           // 0x48
};

// Copies the callable into pWhere: the context, the short and byte, the text, the int and the pointer.
// 0x00000001410EACA0
Callable_1410EACA0* sub_00000001410EACA0(const Callable_1410EACA0* pThis, Callable_1410EACA0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->nShort = pThis->nShort;
    pWhere->nByte = pThis->nByte;
    sub_000000014005CDA0((String_140035890*)pWhere->aText, (const char*)((const void*)pThis->aText[0]), pThis->aText[1]);
    pWhere->nArg = pThis->nArg;
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001417BD4D0;
    return pWhere;
}
