// 0x000000014151EA00  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter). Counts the rule's selected values: walks the map of child entries (+0x48) and adds up,
// per entry, either its narrowed value count (type 1) or the number of its enabled options (other non-zero types).
#include "D2Assert.h"

struct LootFilterOptionRecord;

struct LootFilterRule
{
    char _unk0x000[0xA8];
    unsigned long long pCondition;                     // +0xA8  (name from 0x14151E3C0; read here as a count)
};

struct LootFilterValueRecord
{
    unsigned char nKind;                               // +0x00
    char _unk0x01[0x9];
    unsigned char bScaled;                             // +0x0A
};

bool sub_00000001401BFDA0_SetValue(LootFilterRule* pRule, int nValue);   // 0x00000001401BFDA0

class LootFilterOption
{
public:
    virtual void Fn00(); virtual void Fn08(); virtual void Fn10(); virtual void Fn18();
    virtual void Fn20(); virtual void Fn28(); virtual void Fn30(); virtual void Fn38();
    virtual void Fn40(); virtual void Fn48(); virtual void Fn50(); virtual void Fn58();
    virtual void Fn60();
    virtual int GetValue();                            // +0x68

    char _unk0x08[0x20];
    unsigned char nType;                               // +0x28
    char _unk0x29[0x58 - 0x29];

    bool Check(LootFilterRule* pRule)
    {
        return sub_00000001401BFDA0_SetValue(pRule, GetValue());
    }
};

// blz::vector<LootFilterOption>, as much of it as this needs
struct LootFilterOptionVector
{
    LootFilterOption* pData;                           // +0x00
    unsigned long long nSize;                          // +0x08

    LootFilterOption* begin()
    {
        return pData;
    }

    LootFilterOption* end()
    {
        return pData + nSize;
    }
};

class LootFilterRuleDetailsListEntry
{
public:
    virtual void Fn00(); virtual void Fn08(); virtual void Fn10(); virtual void Fn18();
    virtual void Fn20(); virtual void Fn28(); virtual void Fn30(); virtual void Fn38();
    virtual unsigned long long GetPosition();          // +0x40

    char _unk0x08[0x8];
    LootFilterValueRecord* pValue;                     // +0x10
    char _unk0x18[0x10];
    unsigned char nType;                               // +0x28
    char _unk0x29[0xF];
    LootFilterRule* pRule;                             // +0x38
    char _unk0x40[0x8];
    LootFilterOptionVector tOptions;                   // +0x48
    char _unk0x58[0x8];
    unsigned long long nFirstPosition;                 // +0x60
};

bool sub_000000014151FB50(LootFilterRuleDetailsListEntry* pEntry);   // 0x000000014151FB50

struct LootFilterEntryNode
{
    LootFilterEntryNode* pParent;                      // +0x00
    LootFilterEntryNode* pLeft;                        // +0x08
    LootFilterEntryNode* pRight;                       // +0x10
    char _unk0x18[0x10];
    LootFilterRuleDetailsListEntry tEntry;             // +0x28
};

struct LootFilterEntryIterator
{
    LootFilterEntryNode* pNode;

    LootFilterRuleDetailsListEntry& operator*() const
    {
        return pNode->tEntry;
    }

    bool operator!=(const LootFilterEntryIterator& other) const
    {
        return pNode != other.pNode;
    }

    LootFilterEntryIterator& operator++()
    {
        LootFilterEntryNode* pCurrent = pNode;
        if (pCurrent->pRight)
        {
            pCurrent = pCurrent->pRight;
            while (pCurrent->pLeft)
            {
                pCurrent = pCurrent->pLeft;
            }
        }
        else
        {
            LootFilterEntryNode* pParent = pCurrent->pParent;
            while (pCurrent == pParent->pRight)
            {
                pCurrent = pParent;
                pParent = pParent->pParent;
            }
            if (pCurrent->pRight != pParent)
            {
                pCurrent = pParent;
            }
        }
        pNode = pCurrent;
        return *this;
    }
};

struct LootFilterEntryMap
{
    LootFilterEntryNode tHeader;                       // pParent = root, pLeft = leftmost

    LootFilterEntryIterator begin()
    {
        return { tHeader.pLeft };
    }

    LootFilterEntryIterator end()
    {
        return { &tHeader };
    }
};

template <typename T, typename U>
static __forceinline T NarrowCast(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue);
    return nNarrowValue;
}

class LootFilterRuleDetailsList
{
public:
    char _unk0x00[0x28];
    unsigned char bActive;                             // +0x28
    char _unk0x29[0x1F];
    LootFilterEntryMap tEntries;                       // +0x48

    unsigned short CountSelected();
};

// 0x000000014151EA00
unsigned short LootFilterRuleDetailsList::CountSelected()
{
    unsigned short nTotal = 0;
    if (bActive)
    {
        for (LootFilterEntryIterator it = tEntries.begin(); it != tEntries.end(); ++it)
        {
            LootFilterRuleDetailsListEntry& tEntry = *it;
            unsigned short nCount = 0;
            const unsigned short nValueCount = NarrowCast<unsigned short>(tEntry.pRule->pCondition);
            if (tEntry.nType == 1 && !(tEntry.pValue && tEntry.pValue->nKind == 0x1A))
            {
                nCount = NarrowCast<unsigned short>(tEntry.GetPosition() - tEntry.nFirstPosition);
                if (tEntry.pRule && tEntry.pValue && tEntry.pValue->bScaled && (nValueCount == 1 || nValueCount == 2))
                {
                    nCount = nCount * nValueCount / 3;
                }
            }
            else if (tEntry.nType != 0)
            {
                for (LootFilterOption& tOption : tEntry.tOptions)
                {
                    if (tOption.nType == 1)
                    {
                        if (!sub_000000014151FB50(&tEntry) || !nValueCount || tOption.Check(tEntry.pRule))
                        {
                            ++nCount;
                        }
                    }
                }
            }
            nTotal += nCount;
        }
    }
    return nTotal;
}
