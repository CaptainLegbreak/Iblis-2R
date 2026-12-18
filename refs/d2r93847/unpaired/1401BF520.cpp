// 0x00000001401BF520  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Empties the string at +0x20: releases its buffer down to the default, then terminates it.

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
};

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

struct LootFilterRule
{
    char _unk0x00[0x20];
    LootFilterString tText;                            // +0x20
};

// 0x00000001401BF520
void sub_00000001401BF520_ClearText(LootFilterRule* pRule)
{
    LootFilterString* pText = &pRule->tText;
    sub_0000000140076210_Reserve(pText, 0);
    pText->pData[0] = '\0';
    pText->nLength = 0;
}
