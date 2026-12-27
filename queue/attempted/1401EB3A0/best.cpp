// Writes "<sign>first to second <name>" for a modifier's range: the numbers are printed with the leading '+' of the
// name taken off and put in front, and two negative numbers are shown without their signs.
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline bool IsSame_1401EB3A0(char a, char b) { return a == b; }
inline unsigned long long FindText_1401EB3A0(const char* pData, unsigned long long nSize, const char* pText, unsigned long long nPos, unsigned long long nCount)
{
    if (nPos > nSize)
        return static_cast<unsigned long long>(-1);
    if (!nCount)
        return nPos;
    for (; nPos + nCount <= nSize; ++nPos)
    {
        for (unsigned long long i = 0; i < nCount; ++i)
        {
            if (!IsSame_1401EB3A0(pData[nPos + i], pText[i]))
                goto Next;
        }
        return nPos;
    Next:;
    }
    return static_cast<unsigned long long>(-1);
}
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const String_1400357E0& t);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }

    unsigned long long find(const char* pText, unsigned long long nPos, unsigned long long nCount) const { return FindText_1401EB3A0(pData, nSize, pText, nPos, nCount); }
    unsigned long long find(char c, unsigned long long nPos) const { return find(&c, nPos, 1); }
    void erase(unsigned long long nPos, unsigned long long nCount)
    {
        const unsigned long long nCut = nCount < nSize - nPos ? nCount : nSize - nPos;
        if (nCut > 0)
        {
            char* p = pData;
            const unsigned long long nNew = nSize - nCut;
            if (nNew - nPos)
                memmove(p + nPos, p + nPos + nCut, nNew - nPos);
            pData[nNew] = 0;
            nSize = nNew;
        }
    }
};
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* pText, unsigned long long n) : pData(pText), nSize(n) {}
    StringView_1401A9400() {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
int sub_0000000140B57420(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140B57420
void sub_000000014060D080(void* pOut, unsigned long long nSize, const char* szFormat, const char* szFirst, const char* szSecond);   // 0x000000014060D080

inline void CopyText_1401EB3A0(char* szTo, size_t nSize, const char* szFrom)
{
    const size_t nText = strlen(szFrom);
    size_t nLength = nSize - 1;
    if (nText < nLength)
        nLength = nText;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = 0;
}
inline int Abs_1401EB3A0(int n) { return n < 0 ? -n : n; }

inline StringView_1401A9400 View_1401EB3A0(const char* pText)
{
    StringView_1401A9400 t;
    t.pData = pText;
    t.nSize = strlen(pText);
    return t;
}
inline const char* GetText_1401EB3A0(const StringView_1401A9400& tName) { return static_cast<const char*>(sub_0000000140477D70(&tName)); }

// 0x00000001401EB3A0
void sub_00000001401EB3A0(char* szOut, int nFirst, int nSecond, String_1400357E0 tName, bool bFlag)
{
    StringView_1401A9400 tKey;
    if (bFlag)
        tKey = { "ChronicleModifierRange", 0x16 };
    else
        tKey = { "ChronicleModifierRangeNoParen", 0x1D };
    const char* szText = GetText_1401EB3A0(tKey);
    char szFormat[256] = "";
    szOut[0] = 0;
    const unsigned long long nPlus = tName.find('+', 0);
    if (nPlus != static_cast<unsigned long long>(-1))
    {
        tName.erase(nPlus, nPlus + 1);
        CopyText_1401EB3A0(szOut, 256, nFirst >= 0 ? "+" : "-");
    }
    if (nFirst < 0 && nSecond < 0)
    {
        nFirst = Abs_1401EB3A0(nFirst);
        nSecond = Abs_1401EB3A0(nSecond);
    }
    sub_0000000140B4BB80(szFormat, 256, "%");
    if (tName.nSize != 0)
        sub_0000000140B4BB80(szFormat, 256, tName.pData);
    sub_0000000140B4BB80(szFormat, 256, "d");
    char szFirst[10];
    sub_0000000140B57420(szFirst, 10, szFormat, nFirst);
    char szSecond[10];
    sub_0000000140B57420(szSecond, 10, szFormat, nSecond);
    char szRange[256];
    sub_000000014060D080(szRange, 256, szText, szFirst, szSecond);
    sub_0000000140B4BB80(szOut, 256, szRange);
}
