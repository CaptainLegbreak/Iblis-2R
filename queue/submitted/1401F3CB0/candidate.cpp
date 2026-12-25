#include <string.h>

struct Entry_1401F4220;
Entry_1401F4220* sub_00000001401F48F0(void* pTable, void* pKey);   // 0x00000001401F48F0

struct Registry_1401F3AE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual int GetKey(const char* szName, char* szKey, unsigned long long nSize);   // vtable +0x38
    virtual int IsReady();                  // vtable +0x40
    char aTable[0x48];                      // 0x08

    __forceinline int Has(char* szKey)
    {
        if (IsReady()) return sub_00000001401F48F0(aTable, szKey) != nullptr; return 0;
    }
    int Contains(const char* szName);
};

// The text after a name's '*'.
static __forceinline void CopyAfterStar(const char* szText, char* szBuffer)
{
    for (unsigned int nStar = 0; szText[nStar]; ++nStar)
    {
        if (szText[nStar] == '*')
        {
            unsigned int i = nStar;
            do
            {
                if (i - nStar > 16 || i >= 255)
                    break;
                szBuffer[i - nStar] = szText[i];
                ++i;
            } while (szText[i]);
            *(szBuffer + i) = 0;
            break;
        }
    }
}
// The text before a name's '*'.
static __forceinline void CopyToStar(const char* szText, char* szBuffer)
{
    unsigned int i = 0;
    while (szText[i] != '*' && szText[i] && i <= 61)
    {
        szBuffer[i] = szText[i];
        ++i;
    }
    *(szBuffer + i) = 0;
}

// Whether the registry has the name, under the key that it gives for it or under the text before the '*'.
// 0x00000001401F3CB0
int Registry_1401F3AE0::Contains(const char* szName)
{
    if (szName && *szName && IsReady())
    {
    char szKey[0x100]; memset(szKey, 0, sizeof(szKey)); char szPlain[0x100]; memset(szPlain, 0, sizeof(szPlain));
    CopyToStar(szName, szPlain);
    GetKey(szPlain, szKey, sizeof(szKey));
    if (!szKey[0])
        CopyAfterStar(szName, szKey);
    if (szKey[0] && Has(szKey)) return 1; if (szPlain[0] && Has(szPlain)) return 1; return 0;
    }
    return 0;
}
