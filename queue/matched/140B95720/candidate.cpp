// iblis: std:c++17
// Copy-constructs the elements of [pFirst, pLast) into the storage at pDest and returns the end of the copies.
struct String_1400357E0;
struct StringView_0000000140B87920;

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920
void Object_140B8AA90(void* pDest, const void* pSrc);   // 0x0000000140B8AA90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Optional_0000000140B95720
{
    char aValue[0x50];                    // 0x00
    bool bHasValue;                       // 0x50

    void Construct(const Optional_0000000140B95720& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
        {
            sub_0000000140B87920(reinterpret_cast<String_1400357E0*>(aValue),
                reinterpret_cast<const StringView_0000000140B87920*>(other.aValue));
        }
    }
};

struct Element_0000000140B95720
{
    const char* pName;                    // 0x00
    unsigned long long nNameSize;         // 0x08
    char unk0x10[0x28 - 0x10];
    Optional_0000000140B95720 tOptional;  // 0x28
    unsigned long long nValue;            // 0x80
    char aTail[0x208 - 0x88];             // 0x88
};

// 0x0000000140B95720
Element_0000000140B95720* sub_0000000140B95720(const Element_0000000140B95720* pFirst,
    const Element_0000000140B95720* pLast, Element_0000000140B95720* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        sub_000000014005CDB0(pDest, pFirst->pName, pFirst->nNameSize);
        pDest->tOptional.Construct(pFirst->tOptional);
        pDest->nValue = pFirst->nValue;
        ::Object_140B8AA90(pDest->aTail, pFirst->aTail);
    }
    return pDest;
}
