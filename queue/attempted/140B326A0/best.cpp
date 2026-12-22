#include <cstring>

// Small-string-optimised byte string: bit 0 of the first word marks the inline form, which keeps up to
// 23 bytes at +8 and stores the free room (23 - length) in the last byte.
struct SsoString_140B326A0
{
    unsigned long long bSmall : 1;          // 0x00
    unsigned long long nUnused : 63;
    union
    {
        struct
        {
            char* pData;                    // 0x08
            unsigned int nSize;             // 0x10
            unsigned int nCapacity;         // 0x14
        } tLong;
        struct
        {
            char aBuffer[23];               // 0x08
            unsigned char nRoom;            // 0x1F
        } tShort;
    };
};

void sub_0000000140BCF2F0(SsoString_140B326A0* pString, unsigned int nCapacity);   // 0x0000000140BCF2F0

inline unsigned int Size_140B326A0(const SsoString_140B326A0* pString)
{
    return pString->bSmall ? 23 - pString->tShort.nRoom : pString->tLong.nSize;
}

// Inserts nLength bytes at nPos, growing the storage when needed, and keeps the string null-terminated.
inline void Insert_140B326A0(SsoString_140B326A0* pString, unsigned int nPos, const void* pBytes, unsigned int nLength)
{
    char* pData;
    unsigned int nSize;
    unsigned int nCapacity;
    if (pString->bSmall)
    {
        pData = pString->tShort.aBuffer;
        nSize = 23 - pString->tShort.nRoom;
        nCapacity = 23;
    }
    else
    {
        pData = pString->tLong.pData;
        nSize = pString->tLong.nSize;
        nCapacity = pString->tLong.nCapacity;
    }

    const unsigned int nNewSize = nSize + nLength;
    if (nNewSize > nCapacity)
    {
        sub_0000000140BCF2F0(pString, nNewSize);
        pData = pString->tLong.pData;
    }

    if (nSize - nPos)
        memmove(pData + nPos + nLength, pData + nPos, nSize - nPos);
    memcpy(pData + nPos, pBytes, nLength);

    if (pString->bSmall)
    {
        pString->bSmall = 1;
        pString->tShort.aBuffer[nNewSize] = 0;
        pString->tShort.nRoom = (unsigned char)(23 - nNewSize);
    }
    else
    {
        pString->bSmall = 0;
        pString->tLong.pData[nNewSize] = 0;
        pString->tLong.nSize = nNewSize;
    }
}

// Appends one character.
// 0x0000000140B326A0
void sub_0000000140B326A0(SsoString_140B326A0* pString, char c)
{
    Insert_140B326A0(pString, Size_140B326A0(pString), &c, 1);
}
