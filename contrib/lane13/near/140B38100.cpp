extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Adapter_140B2F0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

__declspec(noalias) Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
__declspec(noalias) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140BC60B0
__declspec(noalias) void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10

// One entry of the encoding header's size table.
struct SizeEntry_140B38100
{
    unsigned int nCount;                    // 0x00
    unsigned int nSize;                     // 0x04
    char unk0x08[0x18 - 0x08];
};

struct Encoding_140B38100
{
    char unk0x00[0x68];
    int nFormat;                            // 0x68
    unsigned char aKey[0x10];               // 0x6C
    unsigned int nDefaultSize;              // 0x7C
    const char* szHeader;                   // 0x80
};

__declspec(noalias) unsigned char sub_0000000140B4BBB0(int nFormat, const char* pBegin, const char* pEnd, SizeEntry_140B38100** ppEntries, unsigned int* pnEntries);   // 0x0000000140B4BBB0
__declspec(noalias) void sub_0000000140B38270(Encoding_140B38100* pThis, unsigned int nSize);   // 0x0000000140B38270

// Works out how much of the encoding file to read for its header: from the header spec when there is one (fails when
// it cannot be parsed or adds up to more than 16 MB), else at most 4 KB.
// 0x0000000140B38100
unsigned char sub_0000000140B38100(Encoding_140B38100* pThis)
{
    unsigned int nSize;
    const char* szHeader = pThis->szHeader;
    if (szHeader && *szHeader)
    {
        SizeEntry_140B38100* pEntries = nullptr;
        unsigned int nEntries = 0;
        unsigned char nError = sub_0000000140B4BBB0(pThis->nFormat, szHeader, szHeader + strlen(szHeader), &pEntries, &nEntries);
        if (!nError)
        {
            SizeEntry_140B38100* pTable = pEntries;
            unsigned int nTotal = 0;
            unsigned int nCount = nEntries;
            for (unsigned int i = 0; i < nCount; ++i)
            {
                if (pTable[i].nCount > 0)
                    nTotal += pTable[i].nSize;
            }
            if (nTotal > 0xFFFFFF)
            {
                sub_0000000140B2F0D0()->Free(pTable);
                nError = 3;
            }
            else
            {
                nSize = nTotal * 24 + 12;
                sub_0000000140B2F0D0()->Free(pTable);
            }
        }

        if (nError)
        {
            char szKey[0x21];
            sub_0000000140BC60B0(szKey, 0x21, pThis->aKey, 0x10);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to extract encoding header size for key: %s", szKey);
            return nError;
        }
    }
    else
    {
        nSize = pThis->nDefaultSize < 0x1000 ? pThis->nDefaultSize : 0x1000;
    }

    sub_0000000140B38270(pThis, nSize);
    return 0;
}
