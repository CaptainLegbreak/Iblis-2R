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


extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" void* memset(void* pTo, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) int __stdcall GetLocaleInfoA(unsigned long nLocale, unsigned long nType, char* szData, int nData);
int sub_000000014144F570();   // 0x000000014144F570
__forceinline const unsigned long long& Min_141469A20(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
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
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            bNotOwned = 0;
            other.nSize = 0;
            other.pData = other.aBuffer;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            this->String_1400357E0::String_1400357E0(other.pData, other.nSize);
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    __forceinline unsigned long long find(char c) const
    {
        for (unsigned long long n = 0; n < nSize; ++n)
            if (pData[n] == c)
                return n;
        return ~0ull;
    }
    // Puts nNew times c in the place of the nCount characters from nPos.
    __forceinline String_1400357E0& replace(unsigned long long nPos, unsigned long long nCount, unsigned long long nNew, char c)
    {
        unsigned long long nLeft = nSize - nPos;
        if (nCount < nLeft)
            nLeft = nCount;
        const unsigned long long nTotal = nSize - nLeft + nNew;
        reserve(nTotal);
        char* const p = pData + nPos;
        const unsigned long long nTail = nSize - nLeft - nPos;
        if (nTail)
            memcpy(p + nNew, p + nLeft, nTail);
        memset(pData + nPos, c, nNew);
        pData[nTotal] = 0;
        nSize = nTotal;
        return *this;
    }
};


struct System_141469A20
{
    String_1400357E0 sub_0000000141469A20();
};

// The language and the country that the machine is set to, as in en_US, or an empty text.
// 0x0000000141469A20
String_1400357E0 System_141469A20::sub_0000000141469A20()
{
    char szName[85];
    const int nLength = GetLocaleInfoA(0, 0x5C, szName, 85);
    if (nLength == 0)
    {
        if (sub_000000014144F570())
            sub_000000014144F570();
        return String_1400357E0();
    }
    String_1400357E0 tName(szName, nLength);
    const unsigned long long nDash = tName.find('-');
    if (nDash != ~0ull)
        tName.replace(nDash, 1, 1, '_');
    return tName;
}
