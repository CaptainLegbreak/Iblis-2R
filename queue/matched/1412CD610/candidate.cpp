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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct Guid_1412CD610
{
    unsigned int a[4];                      // 0x00
};
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(Guid_1412CD610* pGuid);
void sub_0000000140A9F110(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140A9F110
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Digest_1412CD610
{
    alignas(16) unsigned char a[16];        // 0x00
};
inline Digest_1412CD610 Hash_1412CD610(const void* pData, unsigned long long nSize)
{
    Digest_1412CD610 t;
    sub_0000000140A9F110(reinterpret_cast<unsigned int*>(t.a), static_cast<const unsigned char*>(pData), nSize);
    return t;
}
inline void Append_1412CD610(String_1400357E0& t, const String_0000000140B47220& a) { t.append(a.pData, a.nSize); }
inline void Insert_1412CD610(String_1400357E0& t, unsigned long long nWhere, unsigned long long nTimes, char c)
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
// 0x00000001412CD610
String_1400357E0 sub_00000001412CD610()
{
    Guid_1412CD610 tGuid;
    CoCreateGuid(&tGuid);
    Digest_1412CD610 tDigest = Hash_1412CD610(&tGuid, sizeof(tGuid));
    String_1400357E0 tText;
    for (unsigned char n : tDigest.a)
    {
        Append_1412CD610(tText, String_0000000140B47220("%02X", n));
    }
    Insert_1412CD610(tText, 20, 1, '-');
    Insert_1412CD610(tText, 16, 1, '-');
    Insert_1412CD610(tText, 12, 1, '-');
    Insert_1412CD610(tText, 8, 1, '-');
    return String_1400357E0("RT-", 3).append(tText.pData, tText.nSize);
}
