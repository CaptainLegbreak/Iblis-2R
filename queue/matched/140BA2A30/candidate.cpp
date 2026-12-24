struct String_1400357E0
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10
};

struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

struct String_140BA2A30 : String_1400357E0
{
    char _unk0x018[0xD0 - 0x18];

    String_140BA2A30& operator=(const String_140BA2A30& tOther)
    {
        if (this != &tOther)
        {
            const Param2_1400648B0 tLength = { tOther.nSize };
            sub_00000001400648B0(this, tOther.pData, tLength);
        }
        return *this;
    }
};

struct Result_140BA2AE0
{
    unsigned long long nUnknown;                       // +0x00
    unsigned long long nValue;                         // +0x08
    unsigned long long nCount;                         // +0x10
    String_140BA2A30 tText;                            // +0x18

    Result_140BA2AE0& operator=(const Result_140BA2AE0& tOther)
    {
        nUnknown = tOther.nUnknown;
        nValue = tOther.nValue;
        nCount = tOther.nCount;
        tText = tOther.tText;
        return *this;
    }
};

struct Owner_140BA2AE0
{
    char _unk0x000[0x28];
    Result_140BA2AE0* pEntries;                         // +0x28
    unsigned long long nEntries;                       // +0x30
};

// Copies the entry with this handle to pResult; whether there is one.
// 0x0000000140BA2A30
bool sub_0000000140BA2A30(Owner_140BA2AE0* pThis, unsigned long long nHandle, Result_140BA2AE0* pResult)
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
