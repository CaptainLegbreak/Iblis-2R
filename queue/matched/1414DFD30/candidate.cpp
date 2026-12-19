extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A text view: characters and length.
struct View_1414DFD30
{
    const char* pText;
    unsigned long long nLength;
};

inline int Compare_1414DFD30(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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
// 0x00000001414DFD30
bool sub_00000001414DFD30(const View_1414DFD30& tText, const View_1414DFD30& tPrefix)
{
    String_140035890 tHead;
    sub_000000014005CDA0(&tHead, tText.pText, tPrefix.nLength < tText.nLength ? tPrefix.nLength : tText.nLength);
    char* pHead = tHead.pData;
    bool bResult = Compare_1414DFD30(pHead, tHead.nSize, tPrefix.pText, tPrefix.nLength) == 0;
    if (!(tHead.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pHead);
    return bResult;
}
