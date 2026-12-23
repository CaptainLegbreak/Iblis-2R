extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141745158[];   // 0x0000000141745158

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct sub_00000001406B8C50_String
{
    char aStorage[0x20];
};

struct sub_00000001406B8C50_Callable
{
    void** volatile pVtbl;
    void* pField_8;                         // 0x08
    unsigned char nField_10;                // 0x10
    const char* pData;                      // 0x18
    unsigned long long nSize;               // 0x20
};

// 0x00000001406B8C50
sub_00000001406B8C50_Callable* sub_00000001406B8C50(const sub_00000001406B8C50_Callable* pThis, sub_00000001406B8C50_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->nField_10 = pThis->nField_10;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141745158;
    return pWhere;
}
