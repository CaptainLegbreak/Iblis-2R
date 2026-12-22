// Takes the first word of a text: assigns it to the string and, when asked, tells where the rest of the text begins.
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the string assign, as the other units declare it; the operator= name comes from a wrong address comment in one unit
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

inline unsigned long long Min(unsigned long long a, unsigned long long b) { return a < b ? a : b; }

struct String_140236960
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140236960(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    explicit String_140236960(const char* pText) { sub_000000014005CDA0(this, pText, strlen(pText)); }
    ~String_140236960()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    unsigned long long Find(const char* const pText, unsigned long long nPos, unsigned long long nLength) const
    {
        if (nPos + nLength > nSize)
            return ~0ull;
        for (unsigned long long i = nPos; i + nLength <= nSize; ++i)
        {
            unsigned long long j = 0;
            while (true)
            {
                if (j >= nLength)
                    return i;
                if (pData[i + j] != pText[j])
                    break;
                ++j;
            }
        }
        return ~0ull;
    }
    unsigned long long Find(char c, unsigned long long nPos = 0) const { const char* p = &c; return Find(p, nPos, 1); }
    String_140236960 Substr(unsigned long long nPos, unsigned long long nCount) const
    {
        const unsigned long long nLeft = nSize - nPos;
        nCount = nLeft <= nCount ? nLeft : nCount;
        return String_140236960(pData + nPos, nCount);
    }
};

// 0x0000000140236960
bool sub_0000000140236960(const char* szText, void* pWord, const char** ppRest, bool bSkipSpace)
{
    bool bFound = false;
    sub_0000000140069E00(pWord, g_00000001415F6C40, 0);
    if (szText && *szText)
    {
        String_140236960 tText(szText);
        String_140236960 tWord(tText.Substr(0, tText.Find(' ', 0)));
        if (tWord.nSize)
        {
            bFound = true;
            sub_0000000140069E00(pWord, tWord.pData, tWord.nSize);
            if (ppRest)
                *ppRest = szText + (tWord.nSize + bSkipSpace < tText.nSize ? tWord.nSize + bSkipSpace : tText.nSize);
        }
    }
    return bFound;
}
