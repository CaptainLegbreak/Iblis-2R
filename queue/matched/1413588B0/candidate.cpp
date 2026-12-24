// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
struct Guid_1413588B0
{
    unsigned int a[4];                      // 0x00
};
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(Guid_1413588B0* pGuid);
void sub_0000000140B18EA0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B18EA0
struct String_0000000140BC1560
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Digest_1413588B0
{
    alignas(16) unsigned char a[16];        // 0x00
};
inline Digest_1413588B0 Hash_1413588B0(const void* pData, unsigned long long nSize)
{
    Digest_1413588B0 t;
    sub_0000000140B18EA0(reinterpret_cast<unsigned int*>(t.a), static_cast<const unsigned char*>(pData), nSize);
    return t;
}
inline void Append_1413588B0(String_140035890& t, const String_0000000140BC1560& a) { t.append(a.pData, a.nSize); }
inline void Insert_1413588B0(String_140035890& t, unsigned long long nWhere, unsigned long long nTimes, char c)
{
    const unsigned long long nNew = t.nSize + nTimes;
    t.reserve(nNew);
    char* const p = t.pData + nWhere;
    const unsigned long long nRest = t.nSize - nWhere;
    if (nRest)
        memmove(p + nTimes, p, nRest);
    memset(p, c, nTimes);
    t.pData[nNew] = 0;
    t.nSize = nNew;
}

// A new token: a fresh GUID's hash as text in the usual groups, after "RT-".
// 0x00000001413588B0
String_140035890 sub_00000001413588B0()
{
    Guid_1413588B0 tGuid;
    CoCreateGuid(&tGuid);
    Digest_1413588B0 tDigest = Hash_1413588B0(&tGuid, sizeof(tGuid));
    String_140035890 tText;
    for (unsigned char n : tDigest.a)
    {
        Append_1413588B0(tText, String_0000000140BC1560("%02X", n));
    }
    Insert_1413588B0(tText, 20, 1, '-');
    Insert_1413588B0(tText, 16, 1, '-');
    Insert_1413588B0(tText, 12, 1, '-');
    Insert_1413588B0(tText, 8, 1, '-');
    return String_140035890("RT-", 3).append(tText.pData, tText.nSize);
}
