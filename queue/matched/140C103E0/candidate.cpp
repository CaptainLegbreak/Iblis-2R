// iblis: std:c++17
// Copy-constructs the elements of [pFirst, pLast) into the storage at pDest and returns the end of the copies.
struct String_140035890;
struct StringView_0000000140C02510;

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510
void Object_140C05880(void* pDest, const void* pSrc);   // 0x0000000140C05880
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Optional_0000000140C103E0
{
    char aValue[0x50];                    // 0x00
    bool bHasValue;                       // 0x50

    void Construct(const Optional_0000000140C103E0& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
        {
            sub_0000000140C02510(reinterpret_cast<String_140035890*>(aValue),
                reinterpret_cast<const StringView_0000000140C02510*>(other.aValue));
        }
    }
};

struct Element_0000000140C103E0
{
    const char* pName;                    // 0x00
    unsigned long long nNameSize;         // 0x08
    char unk0x10[0x28 - 0x10];
    Optional_0000000140C103E0 tOptional;  // 0x28
    unsigned long long nValue;            // 0x80
    char aTail[0x228 - 0x88];             // 0x88
};

// 0x0000000140C103E0
Element_0000000140C103E0* sub_0000000140C103E0(const Element_0000000140C103E0* pFirst,
    const Element_0000000140C103E0* pLast, Element_0000000140C103E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        sub_000000014005CDA0(pDest, pFirst->pName, pFirst->nNameSize);
        pDest->tOptional.Construct(pFirst->tOptional);
        pDest->nValue = pFirst->nValue;
        ::Object_140C05880(pDest->aTail, pFirst->aTail);
    }
    return pDest;
}
