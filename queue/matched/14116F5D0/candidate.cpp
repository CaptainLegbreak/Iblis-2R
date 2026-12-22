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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int sub_0000000141575480(const char* szLeft, const char* szRight);   // 0x0000000141575480
extern "C" int memcmp(const void*, const void*, unsigned long long);
extern "C" int tolower(int c);

struct String_14116F5D0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10, top bit set: inline storage
    char aBuffer[16];                               // 0x18

    __forceinline String_14116F5D0(const char* p, unsigned long long n) { sub_000000014005CDA0((String_140035890*)this, p, n); }
    __forceinline ~String_14116F5D0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    __forceinline String_14116F5D0 Left(unsigned long long n) const { return String_14116F5D0(pData, n < nSize ? n : nSize); }
    __forceinline int Compare(const char* p, unsigned long long n) const
    {
        unsigned long long nLeft = nSize;
        unsigned long long nCount = nLeft;
        if (nCount > n)
            nCount = n;
        if (nCount != 0)
        {
            int nOrder = memcmp(pData, p, nCount);
            if (nOrder != 0)
                return nOrder;
        }
        return (int)(nLeft - n);
    }
};
struct Reverse_14116F5D0
{
    const char* p;
};
static __forceinline bool SameLetter(char cName, char cHost) { return tolower(cName) == tolower(cHost); }
static __forceinline bool SameLetter2(char cHost, char cName) { return tolower(cHost) == tolower(cName); }

// Whether the host has the name on the certificate: a name that starts with "*." stands for every host that ends like it.
// 0x000000014116F5D0
bool sub_000000014116F5D0(void* pUnused, const String_14116F5D0& tName, const String_14116F5D0& tHost)
{
    if (tName.nSize < 2 || tName.Left(2).Compare("*.", 2) != 0)
        return sub_0000000141575480(tName.pData, tHost.pData) == 0;
    if (tHost.nSize >= tName.nSize)
    {
        Reverse_14116F5D0 tIt{ tName.pData + tName.nSize };
        for (Reverse_14116F5D0 tEnd{ tHost.pData + tHost.nSize }; tIt.p != tName.pData; --tEnd.p)
        {
                        char cName = *--tIt.p;
            if (tolower(cName) != tolower(tEnd.p[-1]))
            {
                if (*tIt.p == '*')
                    return true;
                return false;
            }
        }
        return true;
    }
    return false;
}
