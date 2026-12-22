extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

struct Text_1401ABAA0 : String_140035890
{
    Text_1401ABAA0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~Text_1401ABAA0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pData);
    }
};

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    if (nCommon)
    {
        int nResult = memcmp(pLeft, pRight, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

inline unsigned long long Length(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}

struct Option_1401ABAA0
{
    char pad00[0x0C];
    int nValue;                     // 0x0C
};
bool sub_00000001401AB8F0(Option_1401ABAA0* pOption);   // 0x00000001401AB8F0
const char* sub_0000000140C03BA0();   // 0x0000000140C03BA0

// Sets the option to 0 when the current value text is "true", 1 when it is anything else, and -1 when there is none.
// 0x00000001401ABAA0
void sub_00000001401ABAA0(Option_1401ABAA0* pOption)
{
    if (!sub_00000001401AB8F0(pOption))
    {
        pOption->nValue = -1;
        return;
    }
    bool bOther;
    {
        Text_1401ABAA0 tTrue("true", 4);
        const char* pText = sub_0000000140C03BA0();
        bOther = Compare(tTrue.pData, tTrue.nSize, pText, Length(pText)) != 0;
    }
    pOption->nValue = bOther;
}
