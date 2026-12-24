// Fills the out-string, then stores a copy of it in this object's table under the key and the given index.
struct String_1412CD880
{
    char* pData;                        // +0x00
    unsigned long long nSize;           // +0x08
};

struct Object_1412CD880
{
    void* pUnknown00;                   // +0x00
    unsigned char tTable[8];            // +0x08
};

void sub_00000001412CD610(String_1412CD880* pOut);   // 0x00000001412CD610
void* sub_0000000141288320(void* pTable, void* pKey);   // 0x0000000141288320
struct Value_1412CD950;
struct Map_1412CD950
{
    Value_1412CD950* Get(const unsigned long long& nKey);   // 0x00000001412CD950
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x00000001412CD880
String_1412CD880* sub_00000001412CD880(Object_1412CD880* pThis, String_1412CD880* pOut, void* pKey, unsigned long long nIndex)
{
    sub_00000001412CD610(pOut);
    void* pEntry = sub_0000000141288320(pThis->tTable, pKey);
    ((String_1400357E0*)(((void*)((Map_1412CD950*)pEntry)->Get(*(const unsigned long long*)(&nIndex)))))->assign(pOut->pData, pOut->nSize);
    return pOut;
}
