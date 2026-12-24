struct Unit;

struct D2ItemDataStrc
{
    char unk0x00[0x55];
    unsigned char nQuality;                 // 0x55
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
};

struct Set_140167010;
struct HashMap_14016E920;
bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey);   // 0x0000000140167010
int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey);   // 0x000000014016E920
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_000000014027CFE0(Unit* pUnit, void* pTarget, int* pOut);   // 0x000000014027CFE0
void sub_0000000140168170(D2UnitStrc* pItem, int nValue, bool bFlag, int nControlled, unsigned char nQuality);   // 0x0000000140168170

struct Out_1401F4AD0
{
    int nValue;
    void* pMore;
    Out_1401F4AD0() {}
};

// Applies the local player's action on an item: a quality-4 item also passes on the id stored under the controlled
// unit key (when there is one).
// 0x00000001401F4AD0
void sub_00000001401F4AD0(void* pUnused, D2UnitStrc* pItem)
{
    int nControlled;
    int nQuality_;
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemDataStrc* pItemData = pItem->pItemData;
        nControlled = -1;
        if (pItemData)
        {
            const unsigned char nKind = pItemData->nQuality;
            nQuality_ = nKind;
            if (nKind == 4)
            {
                const unsigned long long nKey = 0x8D4D18A675312BD4ull;
                if (sub_0000000140167010((const Set_140167010*)g_0000000141EF6918, nKey))
                    nControlled = sub_000000014016E920((HashMap_14016E920*)g_0000000141EF6918, nKey);
            }
        }
        else
            nQuality_ = (unsigned char)-1;
    }
    else
    {
        nControlled = -1;
        nQuality_ = 0xFF;
    }

    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    Out_1401F4AD0 tOut;
    if (sub_000000014027CFE0(pPlayer, pItem, &tOut.nValue))
        sub_0000000140168170(pItem, tOut.nValue, true, nControlled, (unsigned char)nQuality_);
}
