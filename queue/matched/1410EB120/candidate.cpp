struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int sub_00000001414E6E40(const char* szLeft, const char* szRight);   // 0x00000001414E6E40
extern "C" int memcmp(const void*, const void*, unsigned long long);
extern "C" int tolower(int c);

struct String_1410EB120
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10, top bit set: inline storage
    char aBuffer[16];                               // 0x18

    __forceinline String_1410EB120(const char* p, unsigned long long n) { sub_000000014005CDB0((String_1400357E0*)this, p, n); }
    __forceinline ~String_1410EB120()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline String_1410EB120 Left(unsigned long long n) const { return String_1410EB120(pData, n < nSize ? n : nSize); }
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
struct Reverse_1410EB120
{
    const char* p;
};
static __forceinline bool SameLetter(char cName, char cHost) { return tolower(cName) == tolower(cHost); }
static __forceinline bool SameLetter2(char cHost, char cName) { return tolower(cHost) == tolower(cName); }

// Whether the host has the name on the certificate: a name that starts with "*." stands for every host that ends like it.
// 0x00000001410EB120
bool sub_00000001410EB120(void* pUnused, const String_1410EB120& tName, const String_1410EB120& tHost)
{
    if (tName.nSize < 2 || tName.Left(2).Compare("*.", 2) != 0)
        return sub_00000001414E6E40(tName.pData, tHost.pData) == 0;
    if (tHost.nSize >= tName.nSize)
    {
        Reverse_1410EB120 tIt{ tName.pData + tName.nSize };
        for (Reverse_1410EB120 tEnd{ tHost.pData + tHost.nSize }; tIt.p != tName.pData; --tEnd.p)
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
