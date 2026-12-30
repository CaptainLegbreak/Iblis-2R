// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
// The string library's search from the end for one of several characters.
static __forceinline unsigned long long FindLastOf(const char* pText, unsigned long long nSize, const char* pSet, unsigned long long nPos, unsigned long long nCount)
{
    if (nPos > nSize)
        nPos = nSize;
    if (!nCount)
        return nPos;
    if (!nSize)
        return ~0ull;
    unsigned long long n = nSize - 1;
    if (nPos < n)
        n = nPos;
    for (;;)
    {
        for (unsigned long long i = 0; i < nCount; ++i)
            if (pText[n] == pSet[i])
                return n;
        if (!n)
            break;
        --n;
    }
    return ~0ull;
}
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

__forceinline unsigned long long RFind(const String_1400357E0& t, char c, unsigned long long nPos = ~0ull) { return FindLastOf(t.pData, t.nSize, &c, nPos, 1); }
// The same text, with its constructor from one that goes away.
struct String_000000014005D040 : String_1400357E0
{
    __forceinline String_000000014005D040() {}
    __forceinline String_000000014005D040(const char* pText, unsigned long long nLength) : String_1400357E0(pText, nLength) {}
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
struct Message_1414639E0
{
    virtual void Slot0();
    virtual String_000000014005D040 GetTypeName() const;
};
// A type's name in two parts: what stands before the last dot and what stands after it.
struct Names_1414639E0
{
    String_000000014005D040 tPackage;                  // 0x00
    String_000000014005D040 tName;                     // 0x28

    __forceinline Names_1414639E0(String_000000014005D040&& tFirst, String_000000014005D040&& tSecond) : tPackage(static_cast<String_000000014005D040&&>(tFirst)), tName(static_cast<String_000000014005D040&&>(tSecond)) {}
    __forceinline Names_1414639E0(String_000000014005D040&& tFirst, const String_000000014005D040& tSecond) : tPackage(static_cast<String_000000014005D040&&>(tFirst)), tName(tSecond.pData, tSecond.nSize) {}
};

// 0x00000001414639E0
Names_1414639E0 sub_00000001414639E0(const Message_1414639E0& tMessage)
{
    const String_000000014005D040& tFull = tMessage.GetTypeName();
    const unsigned long long nDot = RFind(tFull, '.');
    if (nDot != ~0ull)
    {
        const char* const szName = tFull.pData + nDot + 1;
        const unsigned long long nName = Length(szName);
        String_000000014005D040 tName(szName, nName);
        String_000000014005D040 tPackage(tFull.pData, nDot);
        return Names_1414639E0(static_cast<String_000000014005D040&&>(tPackage), static_cast<String_000000014005D040&&>(tName));
    }
    return Names_1414639E0(String_000000014005D040(), tFull);
}
