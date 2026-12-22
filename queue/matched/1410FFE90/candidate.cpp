struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

struct String_1410FFE90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is not owned
    char aBuffer[0x10];                     // 0x18

    String_1410FFE90()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_1410FFE90(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~String_1410FFE90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_1410FFE90& Append(const String_1410FFE90& t)
    {
        sub_000000014005F130(reinterpret_cast<String_140035890*>(this), t.pData, t.nSize);
        return *this;
    }
};
struct String_0000000140BC1560
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Product_1410FFE90
{
    const char* pCode;                      // 0x00
};
struct Result_14008DF30
{
    char unk0x00[0x28];
    bool bHasValue;                         // 0x28

    Result_14008DF30() : bHasValue(false) {}
    Result_14008DF30(const Result_14008DF30& t);
};
struct String_140C19CB0;
Result_14008DF30* sub_0000000140C19CB0(Result_14008DF30* pOut, String_140C19CB0* pString);   // 0x0000000140C19CB0
// Reads a text value of the current user's registry key.
int sub_0000000141132FD0(const String_0000000140BC1560& tKey, const String_1410FFE90& tName, String_1410FFE90* pValue, unsigned int nFlags);   // 0x0000000141132FD0

struct Reader_1410FFE90
{
    Result_14008DF30 sub_00000001410FFE90(const Product_1410FFE90& tProduct);
};

#define LAUNCH_OPTIONS "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\"

// The connection string the Battle.net client left for the product's region in its launch options, or in the client's own
// when the product has none.
// 0x00000001410FFE90
Result_14008DF30 Reader_1410FFE90::sub_00000001410FFE90(const Product_1410FFE90& tProduct)
{
    Result_14008DF30 tResult;
    String_1410FFE90 tRegion;
    int nError = sub_0000000141132FD0(String_0000000140BC1560("%s%s", LAUNCH_OPTIONS, tProduct.pCode), String_1410FFE90("REGION", 6), &tRegion, 0);
    if (nError == 0)
    {
        String_1410FFE90 tName("CONNECTION_STRING_", 18);
        tName.Append(tRegion);
        String_1410FFE90 tValue;
        nError = sub_0000000141132FD0(String_0000000140BC1560("%s%s", LAUNCH_OPTIONS, tProduct.pCode), tName, &tValue, 0);
        if (nError != 0 || tValue.nSize == 0)
            nError = sub_0000000141132FD0(String_0000000140BC1560("%s%s", LAUNCH_OPTIONS, "BNA"), tName, &tValue, 0);
        if (nError == 0 && tValue.nSize != 0)
            sub_0000000140C19CB0(&tResult, reinterpret_cast<String_140C19CB0*>(&tValue));
    }
    return tResult;
}
