#include <string.h>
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
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
struct String_14005CEA0;
void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
template <unsigned int N>
struct String_1408F61B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[N];                        // 0x18

    ~String_1408F61B0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A short string.
struct Text_1408F61B0 : String_1408F61B0<16>
{
    Text_1408F61B0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    Text_1408F61B0(const Text_1408F61B0& tOther) { sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize); }
    Text_1408F61B0& Append(const char* pText, unsigned long long nLength) { return *(Text_1408F61B0*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
};
// A name that seldom leaves its own buffer.
struct Name_1408F61B0 : String_1408F61B0<64>
{
    Name_1408F61B0(const char* szText)
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        const unsigned long long nLength = *szText ? strlen(szText) : 0;
        nCapacity = 63;
        bLocal = 1;
        sub_000000014005CEA0((String_14005CEA0*)this, nLength);
        if (nLength)
            memcpy(pData, szText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};
inline Text_1408F61B0 operator+(const Name_1408F61B0& tName, const char* szText)
{
    Text_1408F61B0 tSum(tName.pData, tName.nSize);
    return tSum.Append(szText, 1);
}

inline unsigned char LowerByte(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c; }
inline unsigned int HashName(const char* szText)
{
    const unsigned char c = (unsigned char)*szText;
    return c ? sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ LowerByte(c)) * 0x1000193) : 0x811C9DC5;
}
inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }
inline int Lower(int c)
{
    if (IsUpper(c))
        c += 0x20;
    return c;
}
inline unsigned int HashText(const char* szText)
{
    return *szText ? sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ (unsigned char)Lower(*szText)) * 0x1000193) : 0x811C9DC5;
}

// The hash of a name; without one, the hash of the empty text.
struct sub_00000001404E6C30
{
    unsigned int nHash;                     // 0x00

    sub_00000001404E6C30();   // 0x00000001404E6C30
};
// The hashes of a curve's name and of its three axes.
struct CurveNames_1408F61B0
{
    unsigned int nName;                     // 0x00
    sub_00000001404E6C30 aAxes[3];          // 0x04

    CurveNames_1408F61B0(const char* szName);
};

// 0x00000001408F61B0
CurveNames_1408F61B0::CurveNames_1408F61B0(const char* szName)
    : nName(0x811C9DC5)
{
    nName = HashName(szName);
    Name_1408F61B0 tName(szName);
    aAxes[0].nHash = HashText((tName + "X").pData);
    aAxes[1].nHash = HashText((tName + "Y").pData);
    aAxes[2].nHash = HashText((tName + "Z").pData);
}
