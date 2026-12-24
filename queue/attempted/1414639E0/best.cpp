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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000000Full;
    }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const char* pText) : String_1400357E0(pText, *pText ? strlen(pText) : 0) {}
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

void sub_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct NameSource_1414639E0
{
    virtual void Slot0();
    virtual String_1400357E0 GetName();
};

struct StringPair_1414639E0
{
    String_1400357E0 tFirst;        // 0x00
    String_1400357E0 tSecond;       // 0x28
};

inline unsigned long long ReverseFind(const String_1400357E0& s, char c, unsigned long long nPos)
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
// 0x00000001414639E0
StringPair_1414639E0* sub_00000001414639E0(StringPair_1414639E0* pResult, NameSource_1414639E0* pSource)
{
    String_1400357E0 tName = pSource->GetName();
    unsigned long long nDot = ReverseFind(tName, '.', ~0ull);
    if (nDot != ~0ull)
    {
        const char* pExtension = tName.pData + nDot + 1;
        String_1400357E0 tExtension(pExtension);
        String_1400357E0 tStem(tName.pData, nDot);
        sub_000000014005D040(&pResult->tFirst, &tStem);
        sub_000000014005D040(&pResult->tSecond, &tExtension);
    }
    else
    {
        String_1400357E0 tEmpty;
        sub_000000014005D040(&pResult->tFirst, &tEmpty);
        sub_000000014005CDB0(&pResult->tSecond, tName.pData, tName.nSize);
    }
    return pResult;
}
