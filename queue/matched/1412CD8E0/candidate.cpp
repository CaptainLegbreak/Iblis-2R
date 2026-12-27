struct Value_1412CD950 { const char* pData; unsigned long long nSize; };
struct Map_1412CD950
{
    Value_1412CD950* Get(const unsigned long long& nKey);   // 0x00000001412CD950
    void* sub_0000000141288210(void* const& pValue);   // 0x0000000141288210
};
struct Object_1412CD8E0
{
    void* pUnknown00;                   // +0x00
    unsigned char tTable[8];            // +0x08
};
struct String_140C2E2D0;
struct Inner_141288320;
struct Map_141288320
{
    Inner_141288320& operator[](const String_140C2E2D0& tKey);   // 0x0000000141288320
};
struct String_1400357E0
{
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    char aData[0x20];
};

// Takes the string kept under the key and the index out of this object's table and gives it back.
// 0x00000001412CD8E0
String_1400357E0* sub_00000001412CD8E0(Object_1412CD8E0* pThis, void* pOut, void* pKey, unsigned long long nIndex)
{
    Inner_141288320* pEntry = &(*(Map_141288320*)pThis->tTable)[*(const String_140C2E2D0*)pKey];
    Value_1412CD950* pValue = ((Map_1412CD950*)pEntry)->Get(*(const unsigned long long*)(&nIndex));
    ((String_1400357E0*)pOut)->String_1400357E0::String_1400357E0(pValue->pData, pValue->nSize);
    Inner_141288320* pEntry2 = &(*(Map_141288320*)pThis->tTable)[*(const String_140C2E2D0*)pKey];
    ((Map_1412CD950*)pEntry2)->sub_0000000141288210(*(void* const*)(&nIndex));
    return (String_1400357E0*)pOut;
}
