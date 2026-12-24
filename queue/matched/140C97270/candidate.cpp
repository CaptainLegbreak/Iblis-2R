#include <string.h>
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
int sub_0000000140B4BC80(const char*, const char*, unsigned long long);   // 0x0000000140B4BC80
struct Record_1401D0020 { unsigned short wUnknown0; unsigned short wNameKey; };
Record_1401D0020* sub_00000001401D0020(unsigned char nVersion, int nId);   // 0x00000001401D0020
extern void* g_00000001419018F8;   // 0x00000001419018F8
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct Item_140C97270
{
    unsigned char nKind;                    // 0x00
    char pad01[0x2F];
    unsigned short wNameKey;                // 0x30
    char pad32[2];
    unsigned char nBaseId;                  // 0x34
    char pad35[0x1E0 - 0x35];
    bool bFlag1E0;                          // 0x1E0
};

struct Filter_140C97270
{
    char pad00[0xA0];
    const char* pText;                      // 0xA0
    unsigned long long nTextLength;         // 0xA8
    char padB0[0x18];
    int nMode;                              // 0xC8

    bool sub_0000000140C97270(const Item_140C97270* pItem) const;
};

// True when `szNeedle` occurs anywhere in the string for `wNameKey` (compared by 0x140B4BC80 at each position).
__forceinline bool Contains_140C97270(unsigned short wNameKey, const char* szNeedle)
{
    unsigned long long nLength = strlen(szNeedle);
    for (const char* p = (const char*)sub_0000000140477C70(wNameKey, g_00000001419018F8); *p; ++p)
    {
        if (!sub_0000000140B4BC80(p, szNeedle, nLength))
            return true;
    }
    return false;
}

// Whether the item passes the text filter: items whose name (or, for kind 0, base name) does not contain the
// filter text always pass; the rest pass according to the filter mode and the item's 0x1E0 flag.
// 0x0000000140C97270
bool Filter_140C97270::sub_0000000140C97270(const Item_140C97270* pItem) const
{
    if (nTextLength)
    {
        if (!Contains_140C97270(pItem->wNameKey, pText))
        {
            if (pItem->nKind)
                return true;
            Record_1401D0020* pBase = sub_00000001401D0020(g_0000000141C78ABF, pItem->nBaseId);
            if (!pBase)
                return true;
            if (!Contains_140C97270(pBase->wNameKey, pText))
                return true;
        }
    }
    switch (nMode)
    {
    case 1:
        if (pItem->bFlag1E0)
            return true;
        break;
    case 2:
    case 3:
        if (!pItem->bFlag1E0)
            return true;
        break;
    }
    return false;
}
