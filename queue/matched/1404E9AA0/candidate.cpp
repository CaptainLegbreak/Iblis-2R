extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141737698[];   // 0x0000000141737698

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct sub_00000001404E9AA0_String
{
    char aStorage[0x20];
};

struct sub_00000001404E9AA0_Callable
{
    void** volatile pVtbl;
    unsigned char nField_8;                 // 0x08
    void* pField_10;                        // 0x10
    const char* pData;                      // 0x18
    unsigned long long nSize;               // 0x20
};

// 0x00000001404E9AA0
sub_00000001404E9AA0_Callable* sub_00000001404E9AA0(const sub_00000001404E9AA0_Callable* pThis, sub_00000001404E9AA0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141737698;
    return pWhere;
}
