#include <string.h>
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
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
template <unsigned int N>
struct String_140968E80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[N];                        // 0x18

    ~String_140968E80()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// A short string.
struct Text_140968E80 : String_140968E80<16>
{
    Text_140968E80(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    Text_140968E80(const Text_140968E80& tOther) { sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize); }
    Text_140968E80& Append(const char* pText, unsigned long long nLength) { return *(Text_140968E80*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
};
// A name that seldom leaves its own buffer.
struct Name_140968E80 : String_140968E80<64>
{
    Name_140968E80(const char* szText)
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        const unsigned long long nLength = *szText ? strlen(szText) : 0;
        nCapacity = 63;
        bLocal = 1;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, szText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};
inline Text_140968E80 operator+(const Name_140968E80& tName, const char* szText)
{
    Text_140968E80 tSum(tName.pData, tName.nSize);
    return tSum.Append(szText, 1);
}

inline unsigned char LowerByte(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c; }
inline unsigned int HashName(const char* szText)
{
    const unsigned char c = (unsigned char)*szText;
    return c ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ LowerByte(c)) * 0x1000193) : 0x811C9DC5;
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
    return *szText ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ (unsigned char)Lower(*szText)) * 0x1000193) : 0x811C9DC5;
}

// The hash of a name; without one, the hash of the empty text.
struct sub_00000001405554E0
{
    unsigned int nHash;                     // 0x00

    sub_00000001405554E0();   // 0x00000001405554E0
};
// The hashes of a curve's name and of its three axes.
struct CurveNames_140968E80
{
    unsigned int nName;                     // 0x00
    sub_00000001405554E0 aAxes[3];          // 0x04

    CurveNames_140968E80(const char* szName);
};

// 0x0000000140968E80
CurveNames_140968E80::CurveNames_140968E80(const char* szName)
    : nName(0x811C9DC5)
{
    nName = HashName(szName);
    Name_140968E80 tName(szName);
    aAxes[0].nHash = HashText((tName + "X").pData);
    aAxes[1].nHash = HashText((tName + "Y").pData);
    aAxes[2].nHash = HashText((tName + "Z").pData);
}
