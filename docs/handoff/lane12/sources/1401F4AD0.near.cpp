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

struct Set_140138B30;
struct HashMap_1401406C0;
bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey);   // 0x0000000140138B30
int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey);   // 0x00000001401406C0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
int sub_0000000140236280(Unit* pUnit, void* pTarget, int* pOut);   // 0x0000000140236280
void sub_0000000140139CB0(D2UnitStrc* pItem, int nValue, bool bFlag, int nControlled, unsigned char nQuality);   // 0x0000000140139CB0

struct Out_1401B22F0
{
    int nValue;
    void* pMore;
    Out_1401B22F0() {}
};

// Applies the local player's action on an item: a quality-4 item also passes on the id stored under the controlled
// unit key (when there is one).
// 0x00000001401B22F0
void sub_00000001401B22F0(void* pUnused, D2UnitStrc* pItem)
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
                if (sub_0000000140138B30((const Set_140138B30*)g_0000000141E076B0, nKey))
                    nControlled = sub_00000001401406C0((HashMap_1401406C0*)g_0000000141E076B0, nKey);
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

    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    Out_1401B22F0 tOut;
    if (sub_0000000140236280(pPlayer, pItem, &tOut.nValue))
        sub_0000000140139CB0(pItem, tOut.nValue, true, nControlled, (unsigned char)nQuality_);
}
