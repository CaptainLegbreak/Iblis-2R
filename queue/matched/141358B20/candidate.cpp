// Fills the out-string, then stores a copy of it in this object's table under the key and the given index.
struct String_141358B20
{
    char* pData;                        // +0x00
    unsigned long long nSize;           // +0x08
};

struct Object_141358B20
{
    void* pUnknown00;                   // +0x00
    unsigned char tTable[8];            // +0x08
};

void sub_00000001413588B0(String_141358B20* pOut);   // 0x00000001413588B0
void* sub_000000014130E910(void* pTable, void* pKey);   // 0x000000014130E910
struct Value_141358BF0;
struct Map_141358BF0
{
    Value_141358BF0* Get(const unsigned long long& nKey);   // 0x0000000141358BF0
};
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x0000000141358B20
String_141358B20* sub_0000000141358B20(Object_141358B20* pThis, String_141358B20* pOut, void* pKey, unsigned long long nIndex)
{
    sub_00000001413588B0(pOut);
    void* pEntry = sub_000000014130E910(pThis->tTable, pKey);
    ((String_140035890*)(((void*)((Map_141358BF0*)pEntry)->Get(*(const unsigned long long*)(&nIndex)))))->assign(pOut->pData, pOut->nSize);
    return pOut;
}
