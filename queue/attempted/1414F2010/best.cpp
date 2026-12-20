#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000000Full;
    }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const char* pText) : String_140035890(pText, *pText ? strlen(pText) : 0) {}
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

void sub_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060

struct NameSource_1414F2010
{
    virtual void Slot0();
    virtual String_140035890 GetName();
};

struct StringPair_1414F2010
{
    String_140035890 tFirst;        // 0x00
    String_140035890 tSecond;       // 0x28
};

inline unsigned long long ReverseFind(const String_140035890& s, char c, unsigned long long nPos)
{
    unsigned long long n = s.nSize;
    unsigned long long i = n < nPos ? n : nPos;
    if (n != 0)
    {
        if (i >= n - 1)
            i = n - 1;
        while (s.pData[i] != c)
        {
            if (i == 0)
                return ~0ull;
            --i;
        }
        return i;
    }
    return ~0ull;
}

// Splits the source's name at its last dot: the part before it and the part after it. Without a dot the first part
// is empty and the second is the whole name.
// 0x00000001414F2010
StringPair_1414F2010* sub_00000001414F2010(StringPair_1414F2010* pResult, NameSource_1414F2010* pSource)
{
    String_140035890 tName = pSource->GetName();
    unsigned long long nDot = ReverseFind(tName, '.', ~0ull);
    if (nDot != ~0ull)
    {
        const char* pExtension = tName.pData + nDot + 1;
        String_140035890 tExtension(pExtension);
        String_140035890 tStem(tName.pData, nDot);
        sub_000000014005D060(&pResult->tFirst, &tStem);
        sub_000000014005D060(&pResult->tSecond, &tExtension);
    }
    else
    {
        String_140035890 tEmpty;
        sub_000000014005D060(&pResult->tFirst, &tEmpty);
        sub_000000014005CDA0(&pResult->tSecond, tName.pData, tName.nSize);
    }
    return pResult;
}
