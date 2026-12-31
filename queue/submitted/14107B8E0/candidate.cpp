struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_14107BAC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is not owned
    char aBuffer[0x10];                     // 0x18

    String_14107BAC0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_14107BAC0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~String_14107BAC0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Launcher_14107CC60
{
    const char* szProduct;                  // 0x00
};
void sub_000000014107CC60(void* pUnused, Launcher_14107CC60* pLauncher);   // 0x000000014107CC60

struct Result_140156D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bHasValue;                         // 0x28

    Result_140156D70() : bHasValue(false) {}
    Result_140156D70(const Result_140156D70& t);
};
struct String_140B9EFE0;
Result_140156D70* sub_0000000140B9EFE0(Result_140156D70* pOut, String_140B9EFE0* pString);   // 0x0000000140B9EFE0

struct String_1400844F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};

struct Text_140156D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    ~Text_140156D70()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut);   // 0x0000000140118C00


// The inlined copy of 0x140156D70: copies the text into an owned string and converts it into the result.
inline Result_140156D70* Convert(Result_140156D70* pOut, const String_1400844F0* pRef)
{
    Text_140156D70 tText;
    tText.bOwned = true;
    sub_000000014005CDB0((String_1400357E0*)&tText, (const char*)pRef->pData, pRef->nSize);
    sub_0000000140118C00(&tText, pOut);
    return pOut;
}
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1400844F0
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0

// Reads a text value of the current user's registry key.
int sub_00000001410AE910(const String_0000000140B47220& tKey, const String_14107BAC0& tName, String_14107BAC0* pValue, bool bClear);   // 0x00000001410AE910
// iblis: differs the callee reads the last argument as a byte

struct Reader_14107BAC0
{
    char pad000[0x150];
    Map_1400844F0 tTokens;                  // 0x150: the web token of each product

    Result_140156D70 sub_000000014107B8E0(const String_140C2E2D0& tProduct);
};

#define LAUNCH_OPTIONS "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\"

// The web token for a product: the one kept from before, or the one the Battle.net client left in its launch options, which is
// then kept and emptied there.
// 0x000000014107B8E0
Result_140156D70 Reader_14107BAC0::sub_000000014107B8E0(const String_140C2E2D0& tProduct)
{
    Result_140156D70 tResult;
    if (sub_00000001400844F0(&tTokens, &tProduct)->nSize != 0)
    {
        Convert(&tResult, sub_00000001400844F0(&tTokens, &tProduct));
    }
    else
    {
        String_14107BAC0 tValue;
        const int nError = sub_00000001410AE910(String_0000000140B47220("%s%s", LAUNCH_OPTIONS, tProduct.pData), String_14107BAC0("WEB_TOKEN", 9), &tValue, true);
        if (nError == 0)
        {
            sub_0000000140B9EFE0(&tResult, reinterpret_cast<String_140B9EFE0*>(&tValue));
            reinterpret_cast<String_1400357E0*>(sub_00000001400844F0(&tTokens, &tProduct))->assign(tResult.pData, tResult.nSize);
            // the first argument isn't in the original and its value isn't known
            sub_000000014107CC60(nullptr, reinterpret_cast<Launcher_14107CC60*>(const_cast<String_140C2E2D0*>(&tProduct)));
        }
    }
    return tResult;
}
