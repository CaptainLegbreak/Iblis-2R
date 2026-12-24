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
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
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
    String_14107BAC0& Append(const String_14107BAC0& t)
    {
        (reinterpret_cast<String_1400357E0*>(this))->append(t.pData, t.nSize);
        return *this;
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

struct Product_14107BAC0
{
    const char* pCode;                      // 0x00
};
struct Result_140156D70
{
    char unk0x00[0x28];
    bool bHasValue;                         // 0x28

    Result_140156D70() : bHasValue(false) {}
    Result_140156D70(const Result_140156D70& t);
};
struct String_140B9EFE0;
Result_140156D70* sub_0000000140B9EFE0(Result_140156D70* pOut, String_140B9EFE0* pString);   // 0x0000000140B9EFE0
// Reads a text value of the current user's registry key.
int sub_00000001410AE910(const String_0000000140B47220& tKey, const String_14107BAC0& tName, String_14107BAC0* pValue, unsigned int nFlags);   // 0x00000001410AE910

struct Reader_14107BAC0
{
    Result_140156D70 sub_000000014107BAC0(const Product_14107BAC0& tProduct);
};

#define LAUNCH_OPTIONS "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\"

// The connection string the Battle.net client left for the product's region in its launch options, or in the client's own
// when the product has none.
// 0x000000014107BAC0
Result_140156D70 Reader_14107BAC0::sub_000000014107BAC0(const Product_14107BAC0& tProduct)
{
    Result_140156D70 tResult;
    String_14107BAC0 tRegion;
    int nError = sub_00000001410AE910(String_0000000140B47220("%s%s", LAUNCH_OPTIONS, tProduct.pCode), String_14107BAC0("REGION", 6), &tRegion, 0);
    if (nError == 0)
    {
        String_14107BAC0 tName("CONNECTION_STRING_", 18);
        tName.Append(tRegion);
        String_14107BAC0 tValue;
        nError = sub_00000001410AE910(String_0000000140B47220("%s%s", LAUNCH_OPTIONS, tProduct.pCode), tName, &tValue, 0);
        if (nError != 0 || tValue.nSize == 0)
            nError = sub_00000001410AE910(String_0000000140B47220("%s%s", LAUNCH_OPTIONS, "BNA"), tName, &tValue, 0);
        if (nError == 0 && tValue.nSize != 0)
            sub_0000000140B9EFE0(&tResult, reinterpret_cast<String_140B9EFE0*>(&tValue));
    }
    return tResult;
}
