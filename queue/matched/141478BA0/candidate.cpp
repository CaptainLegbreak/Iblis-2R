// 0x0000000141478BA0  formats a 16-byte id as a version-4 UUID string (8-4-4-4-12 upper-case hex digits)

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Uuid_141478BA0
{
    unsigned char aBytes[16];       // 0x00
};

extern "C" unsigned long long __cdecl strlen(const char* pText);

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

static __forceinline void WriteHexByte_141478BA0(char* pOut, unsigned long long nByte)
{
    static const char* const s_pDigits = "0123456789ABCDEF";
    pOut[0] = s_pDigits[nByte >> 4];
    pOut[1] = s_pDigits[nByte & 0xF];
}

// 0x0000000141478BA0
String_1400357E0* sub_0000000141478BA0(String_1400357E0* pResult, const Uuid_141478BA0* pUuid)
{
    Uuid_141478BA0 tUuid = {};
    if (pUuid)
        tUuid = *pUuid;
    tUuid.aBytes[6] = (tUuid.aBytes[6] & 0x0F) | 0x40;
    tUuid.aBytes[8] = (tUuid.aBytes[8] & 0x3F) | 0x80;
    char szText[37];
    WriteHexByte_141478BA0(&szText[0], tUuid.aBytes[0]);
    WriteHexByte_141478BA0(&szText[2], tUuid.aBytes[1]);
    WriteHexByte_141478BA0(&szText[4], tUuid.aBytes[2]);
    WriteHexByte_141478BA0(&szText[6], tUuid.aBytes[3]);
    szText[8] = '-';
    WriteHexByte_141478BA0(&szText[9], tUuid.aBytes[4]);
    WriteHexByte_141478BA0(&szText[11], tUuid.aBytes[5]);
    szText[13] = '-';
    WriteHexByte_141478BA0(&szText[14], tUuid.aBytes[6]);
    WriteHexByte_141478BA0(&szText[16], tUuid.aBytes[7]);
    szText[18] = '-';
    WriteHexByte_141478BA0(&szText[19], tUuid.aBytes[8]);
    WriteHexByte_141478BA0(&szText[21], tUuid.aBytes[9]);
    szText[23] = '-';
    WriteHexByte_141478BA0(&szText[24], tUuid.aBytes[10]);
    WriteHexByte_141478BA0(&szText[26], tUuid.aBytes[11]);
    WriteHexByte_141478BA0(&szText[28], tUuid.aBytes[12]);
    WriteHexByte_141478BA0(&szText[30], tUuid.aBytes[13]);
    WriteHexByte_141478BA0(&szText[32], tUuid.aBytes[14]);
    WriteHexByte_141478BA0(&szText[34], tUuid.aBytes[15]);
    szText[36] = 0;
    sub_000000014005CDB0(pResult, szText, szText[0] ? strlen(szText) : 0);
    return pResult;
}
