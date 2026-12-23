struct String_140035890
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10
};

struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

struct String_140C1D700 : String_140035890
{
    char _unk0x018[0xD0 - 0x18];

    String_140C1D700& operator=(const String_140C1D700& tOther)
    {
        if (this != &tOther)
        {
            const Param2_140069E00 tLength = { tOther.nSize };
            sub_0000000140069E00(this, tOther.pData, tLength);
        }
        return *this;
    }
};

struct Result_140C1D7B0
{
    unsigned long long nUnknown;                       // +0x00
    unsigned long long nValue;                         // +0x08
    unsigned long long nCount;                         // +0x10
    String_140C1D700 tText;                            // +0x18

    Result_140C1D7B0& operator=(const Result_140C1D7B0& tOther)
    {
        nUnknown = tOther.nUnknown;
        nValue = tOther.nValue;
        nCount = tOther.nCount;
        tText = tOther.tText;
        return *this;
    }
};

struct Owner_140C1D7B0
{
    char _unk0x000[0x28];
    Result_140C1D7B0* pEntries;                         // +0x28
    unsigned long long nEntries;                       // +0x30
};

// Copies the entry with this handle to pResult; whether there is one.
// 0x0000000140C1D700
bool sub_0000000140C1D700(Owner_140C1D7B0* pThis, unsigned long long nHandle, Result_140C1D7B0* pResult)
{
    bool bFound = false;
    for (unsigned int i = 0; i < pThis->nEntries; ++i)
    {
        if (pThis->pEntries[i].nUnknown == nHandle)
        {
            *pResult = pThis->pEntries[i];
            bFound = true;
            break;
        }
    }
    return bFound;
}
