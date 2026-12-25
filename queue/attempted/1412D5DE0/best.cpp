extern void* g_000000014170DF98[];   // 0x000000014170DF98
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1412AD520
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412AD520() : nBuckets(8), pBuckets(nullptr), nCount(0), fMaxLoad(1.0f) {}
};
void** sub_00000001412AD520(Map_1412AD520* pMap, const String_140C2E2D0* pKey);   // 0x00000001412AD520
struct Attribute_1412D5DE0
{
    char pad00[0x38];
    String_140C2E2D0* pName;                // 0x38
    void* pValue;                           // 0x40
};
struct Message_1412D5DE0
{
    char pad00[0x38];
    String_140C2E2D0** ppNames;             // 0x38
    int nNames;                             // 0x40
    char pad44[0x78 - 0x44];
    String_140C2E2D0* pText;                // 0x78
    int nFirst;                             // 0x80
    int nSecond;                            // 0x84
    char pad88[0xA0 - 0x88];
    Attribute_1412D5DE0** ppAttributes;      // 0xA0
    int nAttributes;                        // 0xA8
};
struct Object_1412D5DE0
{
    void* pVTable;                          // 0x00
    String_1400357E0 tText;                 // 0x08
    int nFirst;                             // 0x30
    int nSecond;                            // 0x34
    Map_1412AD520 tValues;                  // 0x38
};

// Sets the object up from its message: the text, two numbers and the named values, those without one as null.
// 0x00000001412D5DE0
Object_1412D5DE0* sub_00000001412D5DE0(Object_1412D5DE0* pThis, const Message_1412D5DE0* pMessage)
{
    pThis->pVTable = g_000000014170DF98;
    sub_000000014005CDB0(&pThis->tText, pMessage->pText->pData, pMessage->pText->nSize);
    pThis->nFirst = pMessage->nFirst;
    pThis->nSecond = pMessage->nSecond;
    pThis->tValues.Map_1412AD520::Map_1412AD520();
    String_140C2E2D0** ppNamesEnd = pMessage->ppNames + pMessage->nNames;
    for (String_140C2E2D0** ppName = pMessage->ppNames; ppName != ppNamesEnd; ++ppName)
        *sub_00000001412AD520(&pThis->tValues, *ppName) = nullptr;
    Attribute_1412D5DE0** ppEnd = pMessage->ppAttributes + pMessage->nAttributes;
    for (Attribute_1412D5DE0** ppAttribute = pMessage->ppAttributes; ppAttribute != ppEnd; ++ppAttribute)
    {
        void* pValue = (*ppAttribute)->pValue;
        *sub_00000001412AD520(&pThis->tValues, (*ppAttribute)->pName) = pValue;
    }
    return pThis;
}
