extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A text view: characters and length.
struct View_141451700
{
    const char* pText;
    unsigned long long nLength;
};

inline int Compare_141451700(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

// True when tText begins with tPrefix (compared through a copy of the leading part).
// 0x0000000141451700
bool sub_0000000141451700(const View_141451700& tText, const View_141451700& tPrefix)
{
    String_1400357E0 tHead;
    sub_000000014005CDB0(&tHead, tText.pText, tPrefix.nLength < tText.nLength ? tPrefix.nLength : tText.nLength);
    char* pHead = tHead.pData;
    bool bResult = Compare_141451700(pHead, tHead.nSize, tPrefix.pText, tPrefix.nLength) == 0;
    if (!(tHead.nCapacity & 0x8000000000000000ull))
        sub_0000000140B3AC60()->Free(pHead);
    return bResult;
}
