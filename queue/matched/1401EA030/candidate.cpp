#include <cstring>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
String_1400357E0 sub_00000001401E6F80(const char* szText, int nFlags);   // 0x00000001401E6F80
void sub_00000001401EB3A0(char* szOut, int nFirst, int nSecond, String_1400357E0 tName, bool bFlag);   // 0x00000001401EB3A0
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0

inline void CopyText_1401EA030(char* szTo, size_t nSize, const char* szFrom)
{
    const size_t nText = strlen(szFrom);
    size_t nLength = nSize - 1;
    if (nText < nLength)
        nLength = nText;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = 0;
}

// Writes the text of the name with its two numbers put in.
// 0x00000001401EA030
void sub_00000001401EA030(char* szOut, void* pUnused, const char* szName, int nFirst, int nSecond)
{
    char szNumbers[0x100];
    memset(szNumbers, 0, sizeof(szNumbers));
    char szFormat[0x100];
    memset(szFormat, 0, sizeof(szFormat));
    CopyText_1401EA030(szFormat, sizeof(szFormat), szName);
    String_1400357E0 tText = sub_00000001401E6F80(szFormat, 0);
    sub_00000001401EB3A0(szNumbers, nFirst, nSecond, tText, false);
    sub_00000001400D05A0(szOut, reinterpret_cast<void*>(0x400), szFormat, szNumbers);
}
