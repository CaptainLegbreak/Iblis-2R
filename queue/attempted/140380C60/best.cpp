#include "D2Assert.h"
#pragma pack(push,4)
union D2SeedStrc{struct{unsigned nLowSeed,nHighSeed;};unsigned long long lSeed;};
#pragma pack(pop)
struct ItemData{int quality;D2SeedStrc pSeed;char p0C[0xC];unsigned flags;char p1C[0x24];unsigned short format,rarePrefix,rareSuffix,p46,prefix[3],suffix[3];};
struct D2UnitStrc{int type;char p04[12];ItemData*data;char p18[0x1A5];unsigned char version;};
struct D2ItemDropStrc{char p0[0x18];int nItemLvl;char p1C[0x8C];int nPrefix[3],nSuffix[3];};
struct D2PropertyStrc{short code,codeHigh;int layer,min,max;};
struct D2MagicAffixTxt{char p00[0x24];D2PropertyStrc properties[3];char p54[8];unsigned dwGroup;char p60[0x2C];};
D2MagicAffixTxt*Affix(unsigned char,int); // 0x0000000140215A40
unsigned short ITEMS_GetItemFormat(D2UnitStrc*); // 0x000000014022EFB0
void ApplyProperty(unsigned char,int,D2UnitStrc*,D2UnitStrc*,void*,int,int,void*,D2PropertyStrc*,int,int,void*); // 0x0000000140286440
void ITEMS_AssignStaffModsForFormat(D2UnitStrc*,D2ItemDropStrc*); // 0x000000014037EFC0
int MagicRoll(D2UnitStrc*,int,int,int,int,int); // 0x000000014037FB20
// Two original source routes now resolve to the same matched retail function. Preserve both source calls, identical actual ABI, no implementation/clobber claim.
unsigned short RareNew(D2UnitStrc*,int); // 0x000000014037FBA0
unsigned short RareLegacy(D2UnitStrc*,int); // 0x000000014037FBA0
__forceinline unsigned char Version(D2UnitStrc*u){return u?u->version:0;}
__forceinline ItemData*GetData(D2UnitStrc*u){return u&&u->type==4?u->data:nullptr;}
__forceinline void ITEMS_AssignRarePrefix(D2UnitStrc*u,unsigned short n){if(auto d=GetData(u))d->rarePrefix=n;}
__forceinline void ITEMS_AssignRareSuffix(D2UnitStrc*u,unsigned short n){if(auto d=GetData(u))d->rareSuffix=n;}
__forceinline void ITEMS_AssignPrefix(D2UnitStrc*u,unsigned short n,int slot){if(auto d=GetData(u))d->prefix[slot]=n;}
__forceinline void ITEMS_AssignSuffix(D2UnitStrc*u,unsigned short n,int slot){if(auto d=GetData(u))d->suffix[slot]=n;}
__forceinline unsigned short ITEMS_GetPrefixId(D2UnitStrc*u,int slot){auto d=GetData(u);return d?d->prefix[slot]:0;}
__forceinline unsigned short ITEMS_GetSuffixId(D2UnitStrc*u,int slot){auto d=GetData(u);return d?d->suffix[slot]:0;}
__forceinline D2SeedStrc*ITEMS_GetItemSeed(D2UnitStrc*u){auto d=GetData(u);return d?&d->pSeed:nullptr;}
__forceinline unsigned short D2GAME_RollRareAffixInline(D2UnitStrc*u,int prefix){if(ITEMS_GetItemFormat(u)>=1)return RareNew(u,prefix);return RareLegacy(u,prefix);}
__forceinline unsigned sub_RareSeedRoll(D2SeedStrc*s){unsigned long long n=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->lSeed=n;return(unsigned)n;}
__forceinline unsigned sub_RareSeedRollLimited(D2SeedStrc*s,int maximum){if(maximum>0){if((maximum-1)&maximum)return sub_RareSeedRoll(s)%maximum;return sub_RareSeedRoll(s)&(maximum-1);}return 0;}
__forceinline short ITEMS_RollMagicAffixesInline(D2UnitStrc*u,int require,int force,int assign,int prefix,int preferred){return (short)MagicRoll(u,require,force,assign,prefix,preferred);}
__forceinline bool ITEMS_HasAffixOrGroupInline(D2UnitStrc*u,unsigned short affix,int prefix){for(int i=0;i<3;++i){unsigned short id=prefix?ITEMS_GetPrefixId(u,i):ITEMS_GetSuffixId(u,i);if(auto row=Affix(Version(u),id)){auto desired=Affix(Version(u),affix);if(affix==id||desired->dwGroup==row->dwGroup)return true;}}return false;}
__forceinline D2PropertyStrc*Property(D2MagicAffixTxt*r,int index){D2_ASSERT((unsigned)index<3);return &r->properties[index];}
__forceinline void ApplyAffix(D2UnitStrc*u,D2MagicAffixTxt*r){auto v=Version(u);for(int i=0;i<3;++i){auto p=Property(r,i);if(!p||p->code<0)break;ApplyProperty(v,0,nullptr,u,r,i,0,nullptr,p,0,64,nullptr);}}
__forceinline void ITEMS_ApplyRareAffixesInline(D2UnitStrc*u){if(auto d=GetData(u))d->flags&=~0x10u;for(int i=0;i<3;++i){if(auto r=Affix(Version(u),ITEMS_GetPrefixId(u,i)))ApplyAffix(u,r);if(auto r=Affix(Version(u),ITEMS_GetSuffixId(u,i)))ApplyAffix(u,r);}}

// 0x0000000140380C60
int ITEMS_RollCraftedItem(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    const unsigned short nRarePrefix = D2GAME_RollRareAffixInline(pItem, 1);
    const unsigned short nRareSuffix = D2GAME_RollRareAffixInline(pItem, 0);
    if (!nRarePrefix || !nRareSuffix)
    {
        return 0;
    }

    ITEMS_AssignRarePrefix(pItem, nRarePrefix);
    ITEMS_AssignRareSuffix(pItem, nRareSuffix);

    int nPrefixes = 0;
    int nSuffixes = 0;
    D2SeedStrc* pSeed = ITEMS_GetItemSeed(pItem);

    const int nItemLvl = pItemDrop->nItemLvl;
    int nMinAffixes = 1;
    if (nItemLvl > 30)
    {
        nMinAffixes = 2;
    }
    if (nItemLvl > 50)
    {
        nMinAffixes = 3;
    }
    if (nItemLvl > 70)
    {
        nMinAffixes = 4;
    }

    unsigned int nAffixCount = sub_RareSeedRollLimited(pSeed, 5);
    if ((unsigned int)nMinAffixes > nAffixCount)
    {
        nAffixCount = nMinAffixes;
    }

    for (unsigned int i = 0; i < nAffixCount; ++i)
    {
        int bSuffix = sub_RareSeedRoll(pSeed) & 1;
        if (nPrefixes == 3)
        {
            bSuffix = 1;
        }
        else if (nSuffixes == 3)
        {
            bSuffix = 0;
        }

        if (!bSuffix)
        {
            int nAttempt = 0;
            while (1)
            {
                const unsigned short nPrefix = ITEMS_RollMagicAffixesInline(pItem, 1, 1, 0, 1, pItemDrop->nPrefix[nPrefixes]);
                if (!nPrefix) break;
                if (ITEMS_HasAffixOrGroupInline(pItem, nPrefix, 1))
                {
                    if (nAttempt++ > 250)
                    {
                        ITEMS_AssignPrefix(pItem, 0, nPrefixes);
                        break;
                    }
                }
                else
                {
                    ITEMS_AssignPrefix(pItem, nPrefix, nPrefixes);
                    ++nPrefixes;
                    break;
                }
            }
        }
        else
        {
            int nAttempt = 0;
            while (1)
            {
                const unsigned short nSuffix = ITEMS_RollMagicAffixesInline(pItem, 1, 1, 0, 0, pItemDrop->nSuffix[nSuffixes]);
                if (!nSuffix) break;
                if (ITEMS_HasAffixOrGroupInline(pItem, nSuffix, 0))
                {
                    if (nAttempt++ > 250)
                    {
                        ITEMS_AssignSuffix(pItem, 0, nSuffixes);
                        break;
                    }
                }
                else
                {
                    ITEMS_AssignSuffix(pItem, nSuffix, nSuffixes);
                    ++nSuffixes;
                    break;
                }
            }
        }
    }

    ITEMS_ApplyRareAffixesInline(pItem);
    ITEMS_AssignStaffModsForFormat(pItem, pItemDrop);
    return 1;
}
