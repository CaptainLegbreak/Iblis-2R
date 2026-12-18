// 0x000000014151E5B0  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter). For an entry of type 2 whose rule has something at +0xA8, hands the entry's value
// (virtual slot 13) to the rule; otherwise there is nothing to do and it succeeds.

struct LootFilterRule
{
    char _unk0x00[0xA8];
    void* pCondition;                                  // +0xA8
};

bool sub_00000001401BFDA0_SetValue(LootFilterRule* pRule, int nValue);   // 0x00000001401BFDA0

class LootFilterRuleDetailsListEntry
{
public:
    virtual void sub_Slot00() = 0;
    virtual void sub_Slot01() = 0;
    virtual void sub_Slot02() = 0;
    virtual void sub_Slot03() = 0;
    virtual void sub_Slot04() = 0;
    virtual void sub_Slot05() = 0;
    virtual void sub_Slot06() = 0;
    virtual void sub_Slot07() = 0;
    virtual void sub_Slot08() = 0;
    virtual void sub_Slot09() = 0;
    virtual void sub_Slot10() = 0;
    virtual void sub_Slot11() = 0;
    virtual void sub_Slot12() = 0;
    virtual int GetValue() = 0;                        // vtable +0x68

    unsigned char nType;                               // +0x08
    char _unk0x09[0x38 - 0x09];
    LootFilterRule* pRule;                             // +0x38
};

// 0x000000014151E5B0
bool sub_000000014151E5B0_Apply(LootFilterRuleDetailsListEntry* pEntry)
{
    LootFilterRule* pRule = pEntry->pRule;
    if (pRule && pEntry->nType == 2 && pRule->pCondition)
    {
        return sub_00000001401BFDA0_SetValue(pRule, pEntry->GetValue());
    }
    return true;
}
