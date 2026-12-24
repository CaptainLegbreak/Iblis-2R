struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A wide string; its storage is its own unless the top bit of the capacity is set.
struct WideString_1409BA2E0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[8];             // 0x18

    WideString_1409BA2E0(const WideString_1409BA2E0& tOther);
    ~WideString_1409BA2E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            wchar_t* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_00000001409B9FE0(WideString_1409BA2E0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

// A wide string with a 16-character local buffer.
struct WideText_141469C80
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[16];            // 0x18

    ~WideText_141469C80()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            wchar_t* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_00000001412A8360(WideString_1409BA2E0* pString, const WideText_141469C80* pMore);   // 0x00000001412A8360

// A by-value text argument: freed when its capacity is not negative.
struct Text_141469C80
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10  negative: not its own storage

    Text_141469C80(const Text_141469C80& tOther);
    ~Text_141469C80()
    {
        if (nCapacity >= 0)
        {
            wchar_t* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Element_141469C80
{
    char aData[0x38];
};

// The separator-and-format argument: its text first.
struct Format_141469C80 : Text_141469C80
{
    WideText_141469C80 sub_0000000141469D90(const WideString_1409BA2E0* pSoFar, const Element_141469C80* pElement);   // 0x0000000141469D90
};

// Joins the elements: starts with the prefix, then appends each element as the format makes it.
// 0x0000000141469C80
WideString_1409BA2E0* sub_0000000141469C80(WideString_1409BA2E0* pResult, const Element_141469C80* pFirst, const Element_141469C80* pLast,
                                          Text_141469C80 tPrefix, Format_141469C80 tFormat)
{
    sub_00000001409B9FE0(pResult, tPrefix.pData, tPrefix.nSize);
    for (; pFirst != pLast; ++pFirst)
        sub_00000001412A8360(pResult, &tFormat.sub_0000000141469D90(pResult, pFirst));
    return pResult;
}
