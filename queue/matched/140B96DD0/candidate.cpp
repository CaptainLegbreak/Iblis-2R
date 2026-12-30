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

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// A chat's kind and the name it goes by.
struct Kind_140B96F80
{
    int nKind;                              // 0x00
    String_1400357E0 tName;                 // 0x08

    Kind_140B96F80& operator=(const Kind_140B96F80& t)
    {
        nKind = t.nKind;
        tName.assign(t.tName.pData, t.tName.nSize);
        return *this;
    }
};

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long n = nLeft;
    if (nRight < nLeft)
        n = nRight;
    const int nResult = n ? memcmp(pLeft, pRight, n) : 0;
    return nResult ? nResult : static_cast<int>(nLeft - nRight);
}

struct Chats_140B96F80
{
    char a00[0x18];
    Kind_140B96F80* pKinds;                 // 0x18
    unsigned long long nKinds;              // 0x20

    bool sub_0000000140B96F80(const StringView_0000000140077380& tName, Kind_140B96F80* pKind);   // 0x0000000140B96F80
    bool sub_0000000140B96DD0(const StringView_0000000140077380& tName, Kind_140B96F80* pKind);
};

// Finds the open chat that a tab's name stands for, by its kind when the name is one of the fixed ones and by its own name otherwise.
// 0x0000000140B96DD0
bool Chats_140B96F80::sub_0000000140B96DD0(const StringView_0000000140077380& tName, Kind_140B96F80* pKind)
{
    bool bFound = false;
    Kind_140B96F80 tFixed;
    const bool bFixed = sub_0000000140B96F80(tName, &tFixed);
    if (tName.nSize)
    {
        const unsigned long long n = nKinds;
        if (n)
        {
            Kind_140B96F80* const p = pKinds;
            for (int i = 0; static_cast<unsigned long long>(i) < n; ++i)
            {
                if (bFixed)
                {
                    if (p[i].nKind == tFixed.nKind)
                    {
                        *pKind = p[i];
                        bFound = true;
                        break;
                    }
                }
                else if (Compare(p[i].tName.pData, p[i].tName.nSize, tName.pData, tName.nSize) == 0)
                {
                    *pKind = p[i];
                    bFound = true;
                    break;
                }
            }
        }
    }
    return bFound;
}
