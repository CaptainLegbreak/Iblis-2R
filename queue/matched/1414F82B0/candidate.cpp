struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A wide string; its storage is its own unless the top bit of the capacity is set.
struct WideString_140A2CEF0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[8];             // 0x18

    WideString_140A2CEF0(const WideString_140A2CEF0& tOther);
    ~WideString_140A2CEF0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            wchar_t* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_0000000140A2CBF0(WideString_140A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0

// A wide string with a 16-character local buffer.
struct WideText_1414F82B0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[16];            // 0x18

    ~WideText_1414F82B0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            wchar_t* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014132E910(WideString_140A2CEF0* pString, const WideText_1414F82B0* pMore);   // 0x000000014132E910

// A by-value text argument: freed when its capacity is not negative.
struct Text_1414F82B0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10  negative: not its own storage

    Text_1414F82B0(const Text_1414F82B0& tOther);
    ~Text_1414F82B0()
    {
        if (nCapacity >= 0)
        {
            wchar_t* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Element_1414F82B0
{
    char aData[0x38];
};

// The separator-and-format argument: its text first.
struct Format_1414F82B0 : Text_1414F82B0
{
    WideText_1414F82B0 sub_00000001414F83C0(const WideString_140A2CEF0* pSoFar, const Element_1414F82B0* pElement);   // 0x00000001414F83C0
};

// Joins the elements: starts with the prefix, then appends each element as the format makes it.
// 0x00000001414F82B0
WideString_140A2CEF0* sub_00000001414F82B0(WideString_140A2CEF0* pResult, const Element_1414F82B0* pFirst, const Element_1414F82B0* pLast,
                                          Text_1414F82B0 tPrefix, Format_1414F82B0 tFormat)
{
    sub_0000000140A2CBF0(pResult, tPrefix.pData, tPrefix.nSize);
    for (; pFirst != pLast; ++pFirst)
        sub_000000014132E910(pResult, &tFormat.sub_00000001414F83C0(pResult, pFirst));
    return pResult;
}
