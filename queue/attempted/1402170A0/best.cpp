// After Iblis-Codex's INV_AppendShopPriceText (1.14d, Source/D2Client/UI/inv.cpp): the hovered item's trade line. D2R
// reads the inventory panel's mode from the settings map and builds UTF-8 text.
#include <cstring>

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140035890
{
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
struct ItemData_1402170A0
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    ItemData_1402170A0* pItemData;          // 0x10
};

struct Entry_1402170A0
{
    char unk0x00[0x10];
    int* pValue;                            // 0x10
};
struct Node_1402170A0
{
    Node_1402170A0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Entry_1402170A0* pEntry;                // 0x10
};
struct Map_1402170A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1402170A0** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1402170A0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1402170A0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1402170A0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
extern Map_1402170A0* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_00000001419F0968;   // 0x00000001419F0968

void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
char* sub_000000014009D100(char* szText, int nColor);   // 0x000000014009D100
int sub_000000014017E6C0(D2UnitStrc* pItem, unsigned char bPlayerItem, int* pSetIndex, char* szName, bool bShop);   // 0x000000014017E6C0

inline const char* D2LANG_GetStringFromTblIndex(unsigned short nIndex, void* pDefault)
{
    return static_cast<const char*>(sub_00000001404C3B50(nIndex, pDefault));
}

inline void INV_CopyText(char* szDest, const char* szSource, size_t nSize)
{
    const size_t nSource = strlen(szSource);
    const size_t nLength = nSource < nSize - 1 ? nSource : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

inline void Append_1402170A0(String_140035890* pText, const char* szText)
{
    pText->append(szText, *szText ? strlen(szText) : 0);
}

inline int GetSettingInt_1402170A0(unsigned long long nKey)
{
    Node_1402170A0* pNode = g_0000000141EF6918->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

// 0x00000001402170A0
void sub_00000001402170A0(String_140035890* pText, D2UnitStrc* pItem, unsigned char bPlayerItem)
{
    if (!pItem)
        return;

    StringView_1401EB9D0 view = { "newline", 7 };
    const char* szNewline = (const char*)sub_00000001404C3C50(&view);
    const int nMode = GetSettingInt_1402170A0(0x838E27F92C679132ull);
    const bool bShop = nMode == 3;
    char szText[0x400];
    if (bShop && ITEMS_CheckItemFlag(pItem, 0x400000))
    {
        INV_CopyText(szText, D2LANG_GetStringFromTblIndex(0x58DA, g_00000001419F0968), sizeof(szText));
        Append_1402170A0(pText, szNewline);
        Append_1402170A0(pText, sub_000000014009D100(szText, 1));
    }

    memset(szText, 0, sizeof(szText));
    int nSetIndex;
    if (sub_000000014017E6C0(pItem, bPlayerItem, &nSetIndex, szText, bShop))
    {
        if (szText[0])
        {
            Append_1402170A0(pText, szNewline);
            Append_1402170A0(pText, szText);
        }
        return;
    }

    if (nMode != 3)
    {
        INV_CopyText(szText, D2LANG_GetStringFromTblIndex(0xD05, g_00000001419F0968), sizeof(szText));
        Append_1402170A0(pText, szNewline);
        Append_1402170A0(pText, sub_000000014009D100(szText, 1));
    }
}
