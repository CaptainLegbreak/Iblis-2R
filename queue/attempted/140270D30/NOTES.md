
## 2r-lanes0406-esk (esk), 2026-12-24 04:17:50Z

Complete primary Items5710..6197 and Socketables1702 port, six actual inputs/all31 source-known API roles, modern temporary item-stat detachment and cached-result-before-remerge retained. Protected Expire252850 remains wholly opaque with verified2slots; matched Merge254D30 uses Unit*,Unit*,int. No protected/network/loader implementation, no private helper parity or clobber claim. Item448/Book32/NPC76/Set460/Unique348/Magic140 fields independently loader/getter-grounded. Current class threshold8 and intrusive socket iterator guards retained. Full supplied unsigned Ratio28D5F0 body used. Two complete scratch bodies5708raw/5644normalized/native6520; ordinary versus forceinline Ratio visibility completely inert. Early magic-inlining hypothesis was FALSE(all5nativecalls present); NO source change for it. Broad mismatch, no equality or functional-parity proof. No further grammar probes. Prior1 onlyUNTRIED sound-code worker, no prior compile/review denial. Full self-contained553-line valid source follows; no auxiliary include needed.
#include "D2Assert.h"
using Size=unsigned long long;
struct D2UnitStrc;struct StatRecord;struct D2BitBufferStrc;struct Table_1407D2F30;
struct StatList{char p0[0x1C];int flags;char p20[0x58];StatList*parent;char p80[0x60];D2UnitStrc*owner;};
struct InventoryNode{char p0[0x10];D2UnitStrc*next;};
struct ItemData{int quality;char p04[0x14];unsigned flags;char p1C[0x18];short file;char p36[2];int level;char p3C[4];unsigned short format,rarePrefix,rareSuffix,autoAffix,prefix[3],suffix[3];char p54[9];unsigned char earLevel;char p5E[0x42];InventoryNode node;};
struct Inventory{unsigned magic;char p4[0xC];D2UnitStrc*first;};
struct D2UnitStrc{int dwUnitType,dwClassId,id,mode;ItemData*pItemData;char p18[0x70];StatList*stats;Inventory*pInventory;char p98[0x125];unsigned char version;};
struct D2ItemsTxt{char p0[0x80];unsigned dwCode,dwNormCode,dwUberCode,dwUltraCode;char p90[0x44];int dwMinAc,dwMaxAc,dwGambleCost;char pE0[8];int dwCost,dwMinStack,dwMaxStack;char pF4[0x3A];short itemType;char p130[0x90];};
static_assert(sizeof(D2ItemsTxt)==0x1C0,"actual base-item row448");
struct D2MonStatsTxt{char p0[0xFC];short nLevel[3];};
struct D2MagicAffixTxt{char p0[0x84];int dwMultiply,dwAdd;};
struct D2UniqueItemsTxt{char p0[0x80];int dwCostMult,dwCostAdd;char p88[0xD4];};
struct D2SetItemsTxt{char p0[0x3C];int dwCostMult,dwCostAdd;char p44[0x188];};
struct D2BooksTxt{char p0[0x14];int dwCostPerCharge;char p18[8];};
struct D2NpcTxt{unsigned dwNpc;int dwSellMult,dwBuyMult,dwRepMult;int dwQuestFlag[3],dwQuestSellMult[3],dwQuestBuyMult[3],dwQuestRepMult[3],nMaxBuy[3];};
static_assert(sizeof(D2NpcTxt)==0x4C,"exact NPC76 schema");
struct ItemTypeRecord{char p0[0x20];unsigned char nClass;};
struct Tables{char p0[0x258];const Table_1407D2F30*codes;char p260[0xB10];D2NpcTxt*npcs;Size npcCount;char pD80[0x840];D2ItemsTxt*items;unsigned itemCount;char p15CC[0xC4];D2BooksTxt*books;Size bookCount;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
D2ItemsTxt*ItemRow(unsigned char,unsigned); // 0x000000014025BCE0
D2MonStatsTxt*MonRow(unsigned char,int); // 0x000000014006CAE0
D2SetItemsTxt*SetRow(unsigned char,int); // 0x000000014009A8A0
D2UniqueItemsTxt*UniqueRow(unsigned char,int); // 0x000000014009A910
D2MagicAffixTxt*MagicRow(unsigned char,int); // 0x000000014025C940
ItemTypeRecord*TypeRow(unsigned char,int); // 0x000000014026DAD0
StatRecord*StatRow(unsigned char,int); // 0x00000001400F94C0
int Total(StatList*,int,StatRecord*); // 0x0000000140250F10
int Base(StatList*,int,StatRecord*); // 0x0000000140250EA0
int UnitStat(D2UnitStrc*,int,unsigned short); // 0x0000000140254590
int MaxDurability(D2UnitStrc*); // 0x0000000140256330
int IsRepairable(D2UnitStrc*); // 0x000000014026E220
int QuiverType(D2UnitStrc*); // 0x000000014026E350
int NormalCode(D2UnitStrc*); // 0x000000014026EFD0
int Stackable(D2UnitStrc*); // 0x000000014026FA00
int Throwable(D2UnitStrc*); // 0x000000014026FA60
void ItemSkillCosts(D2UnitStrc*,int*,int*,int*,int); // 0x000000014026FE30
int ChargedCosts(D2UnitStrc*,int); // 0x00000001402700E0
void BonusCosts(D2UnitStrc*,int*,int*,int*,int); // 0x0000000140270300
int Gamble(D2UnitStrc*,int); // 0x00000001402709F0
int TotalStack(D2UnitStrc*); // 0x00000001402726B0
int HasDurability(D2UnitStrc*); // 0x0000000140272840
int IsA(D2UnitStrc*,int); // 0x0000000140273980
int FileIndex(D2UnitStrc*); // 0x0000000140273B40
unsigned short Format(D2UnitStrc*); // 0x0000000140275C80
Inventory*InventoryOf(D2UnitStrc*); // 0x000000014027D6D0
int QuestState(D2BitBufferStrc*,int,int); // 0x00000001402CA820
int CodeIndex(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
void Expire(unsigned char,void*); // 0x0000000140252850
void STATLIST_MergeStatLists(D2UnitStrc*,D2UnitStrc*,int); // 0x0000000140254D30
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline ItemData*Data(D2UnitStrc*u){if(u&&u->dwUnitType==4)return u->pItemData;return nullptr;}
__forceinline unsigned Flags(D2UnitStrc*u){auto d=Data(u);return d?d->flags:0;}
__forceinline unsigned CheckFlag(D2UnitStrc*u,unsigned mask,int line=0,const char* file=nullptr);
__forceinline unsigned CheckFlag(D2UnitStrc*u,unsigned mask,int,const char*){return Flags(u)&mask;}
__forceinline int Quality(D2UnitStrc*u){auto d=Data(u);return d?d->quality:2;}
__forceinline int MagicQuality(D2UnitStrc*u){int q=Quality(u);return q>=4&&q<=9;}
__forceinline unsigned short AutoAffix(D2UnitStrc*u){auto d=Data(u);return d?d->autoAffix:0;}
__forceinline unsigned short Prefix(D2UnitStrc*u,int n){auto d=Data(u);if(d&&n>=0&&n<3)return d->prefix[n];return 0;}
__forceinline unsigned short Suffix(D2UnitStrc*u,int n){auto d=Data(u);if(d&&n>=0&&n<3)return d->suffix[n];return 0;}
__forceinline int EarLevel(D2UnitStrc*u){auto d=Data(u);return d?d->earLevel:0;}
__forceinline int MonFile(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType==4);D2_ASSERT(u->pItemData);return u->pItemData->file;}
__forceinline int Stat(D2UnitStrc*u,int id,unsigned short layer=0){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=StatRow(Version(u),id);if(!r)return 0;return Total(s,(id<<16)+layer,r);}
__forceinline int BaseStat(D2UnitStrc*u,int id,unsigned short layer=0){if(!u)return 0;auto r=StatRow(Version(u),id);if(!r)return 0;auto s=u->stats;if(!s)return 0;return Base(s,(id<<16)+layer,r);}
__forceinline int ClassValid(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto row=ItemRow(u->version,u->dwClassId);int type=row?row->itemType:-1;auto t=TypeRow(u->version,type);if(t)return t->nClass<8;}return 0;}
__forceinline D2BooksTxt*BookRow(unsigned char v,unsigned short id){auto t=GetTables(v);if(Size(id)<t->bookCount)return &t->books[id];return nullptr;}
__forceinline D2NpcTxt*NpcRow(unsigned char v,unsigned id){auto t=GetTables(v);for(auto p=t->npcs,e=p+t->npcCount;p!=e;++p)if(p->dwNpc==id)return p;return nullptr;}
__forceinline D2ItemsTxt*ItemInline(unsigned char v,unsigned id){auto t=GetTables(v);if(id<t->itemCount)return &t->items[id];return nullptr;}
__forceinline InventoryNode*Node(D2UnitStrc*u){auto d=Data(u);if(!d)return nullptr;return reinterpret_cast<InventoryNode*>(reinterpret_cast<Size>(d)+0xA0);}
__forceinline D2UnitStrc*NextItem(D2UnitStrc*u){auto n=Node(u);return n?n->next:nullptr;}
__forceinline D2UnitStrc*FirstItem(Inventory*i){if(i&&i->magic==0x1020304)return i->first;return nullptr;}
__forceinline D2UnitStrc*UnitIsItem(D2UnitStrc*u){return u&&u->dwUnitType==4?u:nullptr;}
// Source socket-cost helper1702, current weak inventory API and current intrusive-node getter view. Unsigned adjusted-address projection preserves actual data-null and adjusted-null checks; no null-derived pointer arithmetic or omitted next guard.
__forceinline void SocketCosts(D2UnitStrc*item,int*sell,int*buy,int*repair){int s=0,b=0,r=0;auto inv=InventoryOf(item);if(inv){for(auto cursor=FirstItem(inv);cursor;){auto socket=UnitIsItem(cursor);cursor=NextItem(cursor);if(socket){auto row=ItemInline(Version(socket),socket->dwClassId);int cost=row->dwCost/2;s+=cost;b+=cost;r+=cost;}}*sell+=s;*buy+=b;*repair+=r;}}
// Full Ratio given ordinary inline source visibility, as literal Units3806/MissMode3597 declaration; no noinline attribute or compiler flag.
// Actual supplied modern Ratio body28D5F0:30 /22E1A0:120: strict branches and explicit unsigned32 products; no original signed-overflow assumption.
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if((value>>4)<divisor)return(int)(multiplier*(long long)value/divisor);return(int)(unsigned(multiplier)*unsigned(value/divisor));}if(multiplier>0x10000){if((multiplier>>4)<divisor)return(int)(multiplier*(long long)value/divisor);return(int)(unsigned(value)*unsigned(multiplier/divisor));}return(int)(unsigned(multiplier)*unsigned(value))/divisor;}
// Labelled local current-behavior adapter: cache the computed result BEFORE opaque remerge, matching the caller even if prior output pointers escaped.
__forceinline int Finish(int result,bool detached,D2UnitStrc*player,D2UnitStrc*item,int type){if(detached)STATLIST_MergeStatLists(player,item,type);return result;}
// Complete primary Items.cpp5710..6197 CalculateTransactionCost and1702 SocketCosts. All SIX actual incoming arguments retained; no networking/loader/protected implementation included. Only known ordinary APIs remain opaque.
// Modern local deltas: selling temporarily detaches item's owned stat list from pricing player and restores it; class-specific threshold8; modern record/ItemData/link layouts independently proved by matching loaders/getters and owned whole caller. No private callee parity or clobber claims.

enum{UNIT_ITEM=4,UNIT_INVALID=6};
__forceinline int Ethereal(D2UnitStrc*u){return CheckFlag(u,0x400000)!=0;}
__forceinline int GambleLocal(int level,D2UnitStrc*item){return Gamble(item,level);}

// 0x0000000140270D30
int ITEMS_GetTransactionCost(D2UnitStrc* pPlayer, D2UnitStrc* hItem, int nDifficulty, D2BitBufferStrc* pQuestFlags, int nVendorId, int nTransactionType)
{
    int nSellCost;
    int nBuyCost;
    int nRepCost;
    int nDivisor;

    if (!pPlayer || (hItem ? hItem->dwUnitType : UNIT_INVALID) != UNIT_ITEM)
    {
        return 0x7FFFFFFF;
    }

    const int nLevel = Stat(pPlayer, 12, 0);

    if (nTransactionType == 3 && !IsRepairable(hItem))
    {
        return 0;
    }

    if (CheckFlag(hItem, 0x20000))
    {
        return 1;
    }

    const int nClassId = hItem->dwClassId;
    D2ItemsTxt* pItemsTxtRecord = ItemRow(Version(hItem),nClassId);

    int nQuantity = Stat(hItem, 70, 0);
    if (nQuantity <= 0)
    {
        nQuantity = 1;
    }

    int nReducePricePct = Stat(pPlayer, 87, 0);
    if (nReducePricePct >= 99)
    {
        nReducePricePct = 99;
    }

    if (nTransactionType == 2)
    {
        if (Format(hItem) >= 1)
        {
            int nCost = GambleLocal(nLevel, hItem);
            if (nReducePricePct)
            {
                nCost -= Ratio(nCost, nReducePricePct, 100);
            }
            return nCost;
        }

        const unsigned int dwNormalCode = NormalCode(hItem);
        return ItemRow(Version(hItem),CodeIndex(GetTables(Version(hItem))->codes,dwNormalCode))->dwGambleCost;
    }

    // Labelled modern local temporary-stat detachment. Known APIs stay entirely opaque.
    bool detached=false;int mergeType=0;
    if(nTransactionType==1){auto stats=hItem->stats;auto parent=stats?stats->parent:nullptr;
        if(parent&&parent->flags<0&&parent->owner==pPlayer){mergeType=(~(unsigned(stats->flags)>>30))&1;Expire(Version(hItem),stats);detached=true;}}
    nRepCost = 0;
    nDivisor = 1;

    if (Flags(hItem) & 0x10000)
    {
        nSellCost = EarLevel(hItem) * pItemsTxtRecord->dwCost;
        nBuyCost = nSellCost;
    }
    else if (IsA(hItem, 40))
    {
        D2MonStatsTxt* pMonStatsTxtRecord = MonRow(Version(hItem),MonFile(hItem));
        nSellCost = pItemsTxtRecord->dwCost + (pMonStatsTxtRecord ? 8 * pMonStatsTxtRecord->nLevel[nDifficulty] : 0);
        nBuyCost = nSellCost;
    }
    else if (IsA(hItem, 18))
    {
        D2BooksTxt* pBooksTxtRecord = BookRow(Version(hItem),Suffix(hItem,0));
        D2_ASSERT(pBooksTxtRecord);

        nSellCost = pBooksTxtRecord->dwCostPerCharge * nQuantity + pItemsTxtRecord->dwCost;
        nBuyCost = nSellCost;
    }
    else if (QuiverType(hItem))
    {
        nSellCost = pItemsTxtRecord->dwCost * nQuantity / 1024;
        nBuyCost = nSellCost;
        nRepCost = TotalStack(hItem) * pItemsTxtRecord->dwCost / 1024;
    }
    else if (Stackable(hItem))
    {
        nSellCost = pItemsTxtRecord->dwCost;
        nBuyCost = nSellCost;
        nRepCost = nSellCost;

        nDivisor = TotalStack(hItem) > 1 ? TotalStack(hItem) : 1;
    }
    else
    {
        nSellCost = pItemsTxtRecord->dwCost;
        nRepCost = nSellCost;
        nBuyCost = nSellCost;
    }

    if (IsA(hItem, 50))
    {
        const int nArmorClass = BaseStat(hItem, 31, 0);
        if (pItemsTxtRecord->dwMaxAc - pItemsTxtRecord->dwMinAc + 1 != 0 && pItemsTxtRecord->dwMaxAc)
        {
            nSellCost = pItemsTxtRecord->dwCost * nArmorClass / pItemsTxtRecord->dwMaxAc;
            nBuyCost = pItemsTxtRecord->dwCost * nArmorClass / pItemsTxtRecord->dwMaxAc;
            nRepCost = pItemsTxtRecord->dwCost * nArmorClass / pItemsTxtRecord->dwMaxAc;
        }
    }

    const int bIdentified = CheckFlag(hItem, 0x10, 3044, ".\\ITEMS\\Items.cpp");
    const int bMagic = MagicQuality(hItem);
    const int nQuality = Quality(hItem);

    if (!bMagic)
    {
        ItemSkillCosts(hItem, &nSellCost, &nBuyCost, &nRepCost, nDivisor);
    }

    if (bIdentified)
    {
        int nSell = 0;
        int nBuy = 0;
        int nRep = 0;
        D2MagicAffixTxt* pMagicAffixTxtRecord = MagicRow(Version(hItem),AutoAffix(hItem));
        if (pMagicAffixTxtRecord)
        {
            if (nSellCost > 65535 && pMagicAffixTxtRecord->dwMultiply)
            {
                nSell = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nSellCost / 1024);
                nBuy = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nBuyCost / 1024);
                nRep = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nRepCost / 1024);
            }
            else
            {
                nSell = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nSellCost / 1024;
                nBuy = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nBuyCost / 1024;
                nRep = pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nRepCost / 1024;
            }
        }

        switch (nQuality)
        {
        case 6:
        case 8:
            for (int i = 0; i < 3; ++i)
            {
                pMagicAffixTxtRecord = MagicRow(Version(hItem),Prefix(hItem, i));
                if (pMagicAffixTxtRecord)
                {
                    if (nSellCost > 65535 && pMagicAffixTxtRecord->dwMultiply)
                    {
                        nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nSellCost / 1024);
                        nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nBuyCost / 1024);
                        nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nRepCost / 1024);
                    }
                    else
                    {
                        nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nSellCost / 1024;
                        nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nBuyCost / 1024;
                        nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nRepCost / 1024;
                    }
                }

                pMagicAffixTxtRecord = MagicRow(Version(hItem),Suffix(hItem, i));
                if (pMagicAffixTxtRecord)
                {
                    if (nSellCost > 65535 && pMagicAffixTxtRecord->dwMultiply)
                    {
                        nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nSellCost / 1024);
                        nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nBuyCost / 1024);
                        nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nRepCost / 1024);
                    }
                    else
                    {
                        nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nSellCost / 1024;
                        nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nBuyCost / 1024;
                        nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nRepCost / 1024;
                    }
                }
            }

            BonusCosts(hItem, &nSellCost, &nBuyCost, &nRepCost, nDivisor);
            break;

        case 7:
            if (FileIndex(hItem) >= 0)
            {
                D2UniqueItemsTxt* pUniqueItemsTxtRecord = UniqueRow(Version(hItem),FileIndex(hItem));
                if (pUniqueItemsTxtRecord)
                {
                    if (nSellCost > 65535 && pUniqueItemsTxtRecord->dwCostMult)
                    {
                        nSell += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * (nSellCost / 1024);
                        nBuy += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * (nBuyCost / 1024);
                        nRep += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * (nRepCost / 1024);
                    }
                    else
                    {
                        nSell += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * nSellCost / 1024;
                        nBuy += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * nBuyCost / 1024;
                        nRep += pUniqueItemsTxtRecord->dwCostAdd + pUniqueItemsTxtRecord->dwCostMult * nRepCost / 1024;
                    }
                    break;
                }
            }

        case 4:
            pMagicAffixTxtRecord = MagicRow(Version(hItem),Prefix(hItem, 0));
            if (pMagicAffixTxtRecord)
            {
                if (nSellCost > 65535 && pMagicAffixTxtRecord->dwMultiply)
                {
                    nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nSellCost / 1024);
                    nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nBuyCost / 1024);
                    nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nRepCost / 1024);
                }
                else
                {
                    nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nSellCost / 1024;
                    nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nBuyCost / 1024;
                    nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nRepCost / 1024;
                }
            }

            pMagicAffixTxtRecord = MagicRow(Version(hItem),Suffix(hItem, 0));
            if (pMagicAffixTxtRecord)
            {
                if (nSellCost > 65535 && pMagicAffixTxtRecord->dwMultiply)
                {
                    nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nSellCost / 1024);
                    nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nBuyCost / 1024);
                    nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * (nRepCost / 1024);
                }
                else
                {
                    nSell += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nSellCost / 1024;
                    nBuy += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nBuyCost / 1024;
                    nRep += pMagicAffixTxtRecord->dwAdd + pMagicAffixTxtRecord->dwMultiply * nRepCost / 1024;
                }
            }
            BonusCosts(hItem, &nSellCost, &nBuyCost, &nRepCost, nDivisor);
            break;

        case 5:
        {
            D2SetItemsTxt* pSetItemsTxtRecord = SetRow(Version(hItem),FileIndex(hItem));
            if (pSetItemsTxtRecord)
            {
                if (nSellCost > 65535 && pSetItemsTxtRecord->dwCostMult)
                {
                    nSell += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * (nSellCost / 1024);
                    nBuy += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * (nBuyCost / 1024);
                    nRep += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * (nRepCost / 1024);
                }
                else
                {
                    nSell += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * nSellCost / 1024;
                    nBuy += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * nBuyCost / 1024;
                    nRep += pSetItemsTxtRecord->dwCostAdd + pSetItemsTxtRecord->dwCostMult * nRepCost / 1024;
                }
            }
            break;
        }

        case 1:
            nSell = nSellCost / -2;
            nBuy = nBuyCost / -2;
            nRep = nRepCost / -2;
            break;

        case 3:
        case 9:
            BonusCosts(hItem, &nSellCost, &nBuyCost, &nRepCost, nDivisor);
            break;

        }

        nSellCost += nSell / nDivisor;
        nBuyCost += nBuy / nDivisor;
        nRepCost += nRep / nDivisor;

        if (bMagic)
        {
            ItemSkillCosts(hItem, &nSellCost, &nBuyCost, &nRepCost, nDivisor);
        }
    }

    SocketCosts(hItem, &nSellCost, &nBuyCost, &nRepCost);

    if (CheckFlag(hItem, 0x400000, 3235, ".\\ITEMS\\Items.cpp"))
    {
        nBuyCost /= 4;
    }

    if (ClassValid(hItem))
    {
        nBuyCost /= 4;
    }

    switch (nTransactionType)
    {
    case 1:
        if (Ethereal(hItem) && HasDurability(hItem))
        {
            const int nMaxDurability = MaxDurability(hItem);
            const int nDurability = Stat(hItem, 72, 0);
            if (nMaxDurability && nDurability <= 0)
            {
                nBuyCost = 0;
            }
        }
        break;

    case 3:
        if (!QuiverType(hItem) && !Throwable(hItem) && HasDurability(hItem))
        {
            const int nDurability = Stat(hItem, 72, 0);
            const int nMaxDurability = MaxDurability(hItem);
            if (nMaxDurability && nDurability < nMaxDurability)
            {
                if (Stat(hItem, 252, 0))
                {
                    if (nDurability >= nMaxDurability - 1)
                    {
                        nRepCost = 0;
                    }
                    else
                    {
                        nRepCost = (nMaxDurability - 1) * nRepCost / nMaxDurability;
                    }
                }
                else
                {
                    nRepCost = (nMaxDurability - nDurability) * nRepCost / nMaxDurability;
                }
            }
            else
            {
                nRepCost = 0;
            }
        }
        break;
    }

    D2NpcTxt* pNpcTxtRecord = NpcRow(Version(hItem),nVendorId);
    D2_ASSERT(pNpcTxtRecord);

    if (nSellCost > 65535 && pNpcTxtRecord->dwSellMult)
    {
        nSellCost = nSellCost / 1024 * pNpcTxtRecord->dwSellMult;
    }
    else
    {
        nSellCost = pNpcTxtRecord->dwSellMult * nSellCost / 1024;
    }

    if (nBuyCost > 65535 && pNpcTxtRecord->dwSellMult)
    {
        nBuyCost = nBuyCost / 1024 * pNpcTxtRecord->dwBuyMult;
    }
    else
    {
        nBuyCost = pNpcTxtRecord->dwBuyMult * nBuyCost / 1024;
    }

    if (nRepCost > 65535 && pNpcTxtRecord->dwRepMult)
    {
        nRepCost = nRepCost / 1024 * pNpcTxtRecord->dwRepMult;
    }
    else
    {
        nRepCost = pNpcTxtRecord->dwRepMult * nRepCost / 1024;
    }

    for (int i = 0; i < 3; ++i)
    {
        if (pNpcTxtRecord->dwQuestFlag[i] && (QuestState(pQuestFlags, pNpcTxtRecord->dwQuestFlag[i], 0) == 1
                                              || QuestState(pQuestFlags, pNpcTxtRecord->dwQuestFlag[i], 1) == 1))
        {
            if (nSellCost > 65535 && pNpcTxtRecord->dwQuestSellMult[i])
            {
                nSellCost = nSellCost / 1024 * pNpcTxtRecord->dwQuestSellMult[i];
            }
            else
            {
                nSellCost = pNpcTxtRecord->dwQuestSellMult[i] * nSellCost / 1024;
            }

            if (nBuyCost > 65535 && pNpcTxtRecord->dwQuestBuyMult[i])
            {
                nBuyCost = nBuyCost / 1024 * pNpcTxtRecord->dwQuestBuyMult[i];
            }
            else
            {
                nBuyCost = pNpcTxtRecord->dwQuestBuyMult[i] * nBuyCost / 1024;
            }

            if (nRepCost > 65535 && pNpcTxtRecord->dwQuestRepMult[i])
            {
                nRepCost = nRepCost / 1024 * pNpcTxtRecord->dwQuestRepMult[i];
            }
            else
            {
                nRepCost = pNpcTxtRecord->dwQuestRepMult[i] * nRepCost / 1024;
            }
        }
    }

    if (!IsA(hItem, 18) && !QuiverType(hItem))
    {
        nSellCost = nSellCost * nQuantity;

        if (Stackable(hItem) && IsRepairable(hItem))
        {
            const int nMaxStack = TotalStack(hItem);
            if (nQuantity <= nMaxStack && nQuantity < nMaxStack && !UnitStat(hItem, 253, 0))
            {
                nRepCost *= nMaxStack - nQuantity;
            }
            else
            {
                nRepCost = 0;
            }

            nBuyCost = nMaxStack * nBuyCost - nRepCost;
        }
        else
        {
            nBuyCost = nBuyCost * nQuantity;
        }
    }

    if (nTransactionType == 3 && !Ethereal(hItem))
    {
        nRepCost += ChargedCosts(hItem, 10000);
    }

    const int* pMaxBuy = pNpcTxtRecord->nMaxBuy;
    if (nBuyCost > pMaxBuy[nDifficulty])
    {
        nBuyCost = pMaxBuy[nDifficulty];
    }

    switch (nTransactionType)
    {
    case 1:
        return Finish(nBuyCost < 1 ? 1 : nBuyCost,detached,pPlayer,hItem,mergeType);

    case 3:
        if (nReducePricePct)
        {
            nRepCost -= Ratio(nRepCost, nReducePricePct, 100);
        }
        return Finish(nRepCost < 1 ? 1 : nRepCost,detached,pPlayer,hItem,mergeType);

    default:
        if (nReducePricePct)
        {
            nSellCost -= Ratio(nSellCost, nReducePricePct, 100);
        }
        return Finish(nSellCost < 1 ? 1 : nSellCost,detached,pPlayer,hItem,mergeType);
    }
}
