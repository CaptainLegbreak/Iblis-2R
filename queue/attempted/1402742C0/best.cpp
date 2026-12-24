// Full Items.cpp3853..4045; pure Palette getter CelCmp.cpp2606, no loading or I/O.
#include "D2Assert.h"
using Size=unsigned long long;
struct ItemData{int quality;char p04[0x14];unsigned flags;char p1C[0x18];int file;int level;char p3C[4];unsigned short format,rarePrefix,rareSuffix,autoAffix,prefix[3],suffix[3];};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char p08[8];ItemData*data;char p18[0x1A5];unsigned char version;};
struct D2ItemsTxt{char p0[0x147];unsigned char nHasInv;char p148[9];unsigned char nTransform,nInvTrans;char p153[0x6D];};
struct D2MagicAffixTxt{char p0[0x56];unsigned char nTransformColor;};
struct D2UniqueItemsTxt{char p0[0x3C];signed char nChrTransform,nInvTransform;};
struct D2SetItemsTxt{char p0[0x44];signed char nChrTransform,nInvTransform;};
struct D2StatesTxt{char p0[0x2A];short wItemType;unsigned char nItemTrans;};
struct Inventory{unsigned magic;char p04[0xC];D2UnitStrc*first;};
struct ColorStateArray{short*data;Size count;};
struct Tables{char p0[0x4E8];ColorStateArray colorStates;char p4F8[0x10C8];D2ItemsTxt*items;unsigned itemCount;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// Non-original active palette row view: actual current active9x21 palette window (bounds9/21, stride21*256); no claim about unknown trailing backing storage.
struct PaletteSet{unsigned char colors[21][256];};
extern PaletteSet palettes[9]; // 0x0000000141F58F00
D2SetItemsTxt*SetRow(unsigned char,int); // 0x000000014009A8A0
D2UniqueItemsTxt*UniqueRow(unsigned char,int); // 0x000000014009A910
D2StatesTxt*StateRow(unsigned char,int); // 0x00000001401B75D0
D2ItemsTxt*ItemRow(unsigned char,unsigned); // 0x000000014025BCE0
D2MagicAffixTxt*MagicRow(unsigned char,int); // 0x000000014025C940
int MaxSockets(D2UnitStrc*); // 0x0000000140272940
int IsA(D2UnitStrc*,int); // 0x0000000140273980
int FileIndex(D2UnitStrc*); // 0x0000000140273B40
// Address-only extracted socketed-gem color block, full Items.cppdefault case and actual four-input caller flow; no helper body/parity.
unsigned char*SocketColor(D2UnitStrc*,D2UnitStrc*,unsigned char*,int); // 0x0000000140274180
Inventory*InventoryOf(D2UnitStrc*); // 0x000000014027D6D0
int CheckState(D2UnitStrc*,int); // 0x000000014029D380
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline D2ItemsTxt*ItemRowInline(unsigned char v,unsigned id){auto t=GetTables(v);if(id<t->itemCount)return &t->items[id];return nullptr;}
__forceinline unsigned char Version(D2UnitStrc*u){return u?u->version:0;}
__forceinline int Class(D2UnitStrc*u){return u?u->dwClassId:-1;}
__forceinline ItemData*Data(D2UnitStrc*u){if(u&&u->dwUnitType==4)return u->data;return nullptr;}
__forceinline int Quality(D2UnitStrc*u){if(auto d=Data(u))return d->quality;return 2;}
__forceinline unsigned short Suffix(D2UnitStrc*u,int i){if(auto d=Data(u))return d->suffix[i];return 0;}
__forceinline unsigned short Prefix(D2UnitStrc*u,int i){if(auto d=Data(u))return d->prefix[i];return 0;}
__forceinline unsigned short AutoAffix(D2UnitStrc*u){if(auto d=Data(u))return d->autoAffix;return 0;}
__forceinline unsigned ItemFlag(D2UnitStrc*u,unsigned bit){if(auto d=Data(u))return d->flags&bit;return 0;}
__forceinline int Socketable(D2UnitStrc*u){if(u&&u->dwUnitType==4){if(auto r=ItemRow(Version(u),Class(u)))return r->nHasInv;}return 0;}
__forceinline unsigned char Pack(int transform,int color){if(transform<=0||transform>=9||color<0||color>=21)return 0;unsigned char packed=color&31;packed+=transform<<5;return packed;}
__forceinline unsigned char*Transform(int set,int index){if(set<9&&index<21&&set!=0&&(set<=2||set>4))return palettes[set].colors[index];return nullptr;}

// 0x00000001402742C0
unsigned char* ITEMS_GetColor(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType)
{
    D2MagicAffixTxt* pMagicAffixTxtRecord;
    int i;

    if (pItem)
    {
        if (pPlayer)
        {
            auto& states=GetTables(pPlayer->version)->colorStates;
            auto first=states.data;auto last=first+states.count;
            for(auto at=first;at!=last;++at)
            {
                const short nState=*at;
                if (CheckState(pPlayer, nState))
                {
                    D2StatesTxt* pStatesTxtRecord = StateRow(Version(pPlayer),nState);
                    if (pStatesTxtRecord && pStatesTxtRecord->nItemTrans < 0x15 && IsA(pItem, pStatesTxtRecord->wItemType))
                    {
                        if (D2ItemsTxt* pItemsTxtRecord = ItemRow(Version(pItem),Class(pItem)))
                        {
                            return Transform(pItemsTxtRecord->nTransform, pStatesTxtRecord->nItemTrans);
                        }
                    }
                }
            }
        }

        switch (Quality(pItem))
        {
        case 4:
        case 6:
            i = 0;
            do
            {
                pMagicAffixTxtRecord = MagicRow(Version(pItem),Suffix(pItem, i));
                if (pMagicAffixTxtRecord && pMagicAffixTxtRecord->nTransformColor != 0xFF)
                {
                    D2ItemsTxt* pItemsTxtRecord = ItemRow(Version(pItem),!pItem ? -1 : pItem->dwClassId);
                    *pColor = Pack(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);

                    if (nTransType)
                    {
                        return Transform(pItemsTxtRecord->nInvTrans, pMagicAffixTxtRecord->nTransformColor);
                    }

                    return Transform(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);
                }
                ++i;
            }
            while (i < 3);

            i = 0;
            do
            {
                pMagicAffixTxtRecord = MagicRow(Version(pItem),Prefix(pItem, i));
                if (pMagicAffixTxtRecord && pMagicAffixTxtRecord->nTransformColor != 0xFF)
                {
                    D2ItemsTxt* pItemsTxtRecord = ItemRowInline(Version(pItem),!pItem ? -1 : pItem->dwClassId);
                    *pColor = Pack(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);

                    if (nTransType)
                    {
                        return Transform(pItemsTxtRecord->nInvTrans, pMagicAffixTxtRecord->nTransformColor);
                    }

                    return Transform(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);
                }
                ++i;
            }
            while (i < 3);
            break;

        case 7:
        {
            D2ItemsTxt* pItemsTxtRecord = ItemRow(Version(pItem),pItem->dwClassId);
            if (!pItemsTxtRecord)
            {
                return 0;
            }

            if (FileIndex(pItem) < 0)
            {
                return 0;
            }

            D2UniqueItemsTxt* pUniqueItemsTxtRecord = UniqueRow(Version(pItem),FileIndex(pItem));
            if (!pUniqueItemsTxtRecord)
            {
                return 0;
            }

            if (nTransType)
            {
                if (pUniqueItemsTxtRecord->nInvTransform < 0)
                {
                    return 0;
                }

                int const nUniqueColor = pUniqueItemsTxtRecord->nChrTransform;
                *pColor = Pack(pItemsTxtRecord->nTransform, nUniqueColor);
                int const nInventoryTransform = pItemsTxtRecord->nInvTrans;
                return Transform(nInventoryTransform, pUniqueItemsTxtRecord->nInvTransform);
            }

            if (pUniqueItemsTxtRecord->nChrTransform < 0)
            {
                return 0;
            }

            *pColor = Pack(pItemsTxtRecord->nTransform, pUniqueItemsTxtRecord->nChrTransform);
            return Transform(pItemsTxtRecord->nTransform, pUniqueItemsTxtRecord->nChrTransform);
        }
        case 5:
        {
            D2ItemsTxt* pItemsTxtRecord = ItemRow(Version(pItem),!pItem ? -1 : pItem->dwClassId);
            if (!pItemsTxtRecord)
            {
                return 0;
            }

            D2SetItemsTxt* pSetItemsTxtRecord = SetRow(Version(pItem),FileIndex(pItem));
            if (!pSetItemsTxtRecord)
            {
                return 0;
            }

            if (nTransType)
            {
                if (pSetItemsTxtRecord->nInvTransform < 0)
                {
                    return 0;
                }

                int const nTransform = pItemsTxtRecord->nTransform;
                int const nSetColor = pSetItemsTxtRecord->nChrTransform;
                *pColor = Pack(nTransform, nSetColor);
                return Transform(pItemsTxtRecord->nInvTrans, pSetItemsTxtRecord->nInvTransform);
            }

            if (pSetItemsTxtRecord->nChrTransform < 0)
            {
                return 0;
            }

            *pColor = Pack(pItemsTxtRecord->nTransform, pSetItemsTxtRecord->nChrTransform);
            return Transform(pItemsTxtRecord->nTransform, pSetItemsTxtRecord->nChrTransform);
        }
        default:
            if (Socketable(pItem) && (unsigned char)MaxSockets(pItem)>0 && ItemFlag(pItem,0x800))
            {
                auto inventory=InventoryOf(pItem);
                if(inventory&&inventory->magic==0x1020304)
                {
                    auto first=inventory->first;
                    if(first)
                    {
                        auto socket=first->dwUnitType==4?first:nullptr;
                        if(auto result=SocketColor(pItem,socket,pColor,nTransType))return result;
                    }
                }
            }
            break;
        }

        pMagicAffixTxtRecord = MagicRow(Version(pItem),AutoAffix(pItem));
        if (pMagicAffixTxtRecord && pMagicAffixTxtRecord->nTransformColor != 0xFF)
        {
            D2ItemsTxt* pItemsTxtRecord = ItemRowInline(Version(pItem),!pItem ? -1 : pItem->dwClassId);
            *pColor = Pack(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);

            if (nTransType)
            {
                return Transform(pItemsTxtRecord->nInvTrans, pMagicAffixTxtRecord->nTransformColor);
            }

            return Transform(pItemsTxtRecord->nTransform, pMagicAffixTxtRecord->nTransformColor);
        }
    }

    return 0;
}
