struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct StringView;
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: not on the heap
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
    __forceinline String_000000014005D040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline explicit String_000000014005D040(const StringView& t);
    __forceinline ~String_000000014005D040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Array_14005CE30;
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CCD0
inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Array_14005CE30
{
    String_000000014005D040* pData;         // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(String_000000014005D040&& tValue)
    {
        const long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014005CCD0(this, nCapacity + 1);
        String_000000014005D040* const pEnd = pData + nCount;
        String_000000014005D040* pSource;
        if ((unsigned long long)nIndex < nCount)
            pSource = pData + nIndex;
        else
            pSource = &tValue;
        new (pEnd) String_000000014005D040((String_000000014005D040&&)*pSource);
        ++nCount;
    }
};
template <class T> __forceinline const T& Min(const T& a, const T& b) { return a >= b ? b : a; }
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView() : pData(""), nSize(0) {}
    __forceinline StringView(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    __forceinline StringView Substring(unsigned long long nFrom, unsigned long long nLength) const { return StringView(pData + nFrom, Min(nLength, nSize - nFrom)); }
};
__forceinline String_000000014005D040::String_000000014005D040(const StringView& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
// Where a group of a match lies in the text.
class sub_000000014130A6A0
{
public:
    sub_000000014130A6A0();   // 0x000000014130A6A0

    int m_nFirst;                           // 0x00
    int m_nSecond;                          // 0x04
};
// pcre_exec.
int sub_000000014125FAE0(const void* pCode, const void* pExtra, const char* szSubject, int nLength, int nStart, int nOptions, int* pOffsets, int nOffsets);   // 0x000000014125FAE0
struct RegEx
{
    void* pCode;                            // 0x00
    void* pExtra;                           // 0x08

    int Match(const StringView& tText, Array_14005CE30& tGroups) const;
};

// Matches a text and adds what every group found; returns the number of groups.
// 0x000000014131A150
int RegEx::Match(const StringView& tText, Array_14005CE30& tGroups) const
{
    sub_000000014130A6A0 aRanges[27];
    const int nGroups = sub_000000014125FAE0(pCode, pExtra, tText.pData, (int)tText.nSize, 0, 0, &aRanges[0].m_nFirst, 54);
    if (nGroups < 1)
        return nGroups;
    for (int i = 0; i < nGroups; ++i)
    {
        tGroups.PushBack(String_000000014005D040(aRanges[i].m_nFirst != -1 && aRanges[i].m_nSecond != -1 ? tText.Substring(aRanges[i].m_nFirst, aRanges[i].m_nSecond - aRanges[i].m_nFirst) : StringView()));
    }
    return nGroups;
}
