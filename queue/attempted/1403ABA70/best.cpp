// iblis: std:c++17
// Complete PLAYERSTATS_LevelUp primary Unknown_00570420.cpp177.
// Current client cache resolution uses complete Clients.cpp264 GetPlayerFromClient.
// All stat, item/vitals, player-iteration and game-information APIs stay opaque.
#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;struct Client;
struct PlayerData{char pad[0xF0];Client*client;};
struct StatList;
struct D2UnitStrc{int type,cls,id,mode;PlayerData*data;char pad18[0x70];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];D2UnitStrc*soundUnit;char padC0[0x64];unsigned flags,flagsEx;char pad12C[0x91];unsigned char version;};
struct Client{char pad0[0x29C];int unitType,unitId;char pad2A4[4];D2UnitStrc*unit;char pad2B0[0x30];D2GameStrc*game;char pad2E8[0x228];unsigned flags;char pad514[0x144];Client*next;};
struct GameInformation{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Update(unsigned short,const char*,unsigned short,unsigned short);};
// Opaque ordinary game-information interface; modern virtual slot40 carries the complete primary callback operands.
struct D2GameStrc{char pad0[8];unsigned short id;char padA[0xF8];unsigned char cachedLevel;char pad103[3];unsigned char version;char pad107[0x19329];GameInformation*info;};
struct CharRecord{char pad0[0x3F];unsigned char lifePerLevel,staminaPerLevel,manaPerLevel;char pad42[0xA];signed char statPerLevel,skillPerLevel;char pad4E[0x86];};
static_assert(sizeof(CharRecord)==0xD4,"actual character row");
struct Tables{char pad0[0x1278];CharRecord*chars;unsigned long long count;};
struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[4]; // 0x141E14C40
struct Record_1400F94C0;
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int Base(StatList*,int,Record_1400F94C0*); // 0x140250EA0
// iblis: differs same independently verified stat-list/key/record physical inputs.
int Total(StatList*,int,Record_1400F94C0*); // 0x140250F10
// iblis: differs same independently verified stat-list/key/record physical inputs.
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x140254410
// iblis: differs actual Unit pointer alias, independently matched setter fourthushort retained.
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x140254130
D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
int sub_0000000140241200(unsigned char,unsigned,unsigned); // 0x140241200
unsigned sub_0000000140241190(unsigned char,int,int); // 0x140241190
void sub_000000014031DD40(D2GameStrc*,D2UnitStrc*); // 0x14031DD40
void sub_000000014031BC80(D2GameStrc*,D2UnitStrc*,int); // 0x14031BC80
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
const char*sub_0000000140281AC0(D2UnitStrc*); // 0x140281AC0
// iblis: differs actual Unit/player-name pointer view of the same API.
void sub_00000001403ABA60(void*,void*,void*); // 0x1403ABA60
void sub_0000000140378EF0(D2GameStrc*,void(*)(void*,void*,void*),void*); // 0x140378EF0
// iblis: differs actual living-player iterator callback aliases, allthree slots retained.
struct Registry_14028B4C0;
Registry_14028B4C0*Events(); // 0x14028B4C0
struct StatIncrease{D2UnitStrc*unit;int stat,value;};
void Notify(char*,const StatIncrease*); // 0x1400780C0
// iblis: differs same known generic event API with actual sixteen-byte stat-increase payload.
// Non-original internal-linkage noinline copies of COMPLETE already matched Base/Search bodies.
// These preserve actual call boundaries while exposing truthful source memory behavior; no clobber/purity attributes.
namespace KnownBase {
struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_140250C10
{
    Entry_140250C10* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

inline Entry_140250C10* LowerBound_140250C10(Entry_140250C10* pFirst, Entry_140250C10* pLast, int nKey)
{
    while (pFirst != pLast)
    {
        Entry_140250C10* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// Non-original index-return lookup boundary models the observed signed-index result check.
inline int FindIndex(Table_140250C10* table,int key) {
 auto* first=LowerBound_140250C10(table->pEntries,table->pEntries+table->nCount,key);
 if(first!=table->pEntries+table->nCount && first->nKey==key)return (int)(first-table->pEntries);
 return -1;
}
// 0x0000000140250C10
__declspec(noinline) static Entry_140250C10* sub_0000000140250C10(Table_140250C10* table,int key) {
 int i=FindIndex(table,key);
 return i>=0?table->pEntries+i:nullptr;
}

struct Table_140250EA0
{
    char _unk0x00[0xB8];
};

struct Entry_140250EA0
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_140250EA0_Kind
{
    MODE_140250EA0_0 = 0,
    MODE_140250EA0_1 = 1,
};

struct Mode_140250EA0
{
    Mode_140250EA0_Kind nMode;      // 0x00
};

struct StatList
{
    char _unk0x00[0x1C];
    int flags;                      // 0x1C
    char _unk0x20[0x10];
    Table_140250EA0 tPrimary;       // 0x30
    Table_140250EA0 tSecondary;     // 0xE8
};

struct StatRecord
{
    char _unk0x00[5];
    unsigned char nFlags;           // 0x05
    char _unk0x06[0x0E];
    unsigned char nShift;           // 0x14
    char _unk0x15[0x13];
    int nMinimum;                   // 0x28
};

struct Entry_140250C10;
struct Table_140250C10;
Entry_140250C10* sub_0000000140250C10(Table_140250C10* pTable, int nKey);   // 0x0000000140250C10

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_140250EA0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x0000000140250EA0
__declspec(noinline) static int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord)
{
    Entry_140250EA0* pEntry = ((Entry_140250EA0*)sub_0000000140250C10((Table_140250C10*)&pStatList->tPrimary, nKey));
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pRecord && (pRecord->nFlags & 2) && pStatList->flags < 0)
    {
        Mode_140250EA0* pModeLocal = *(Mode_140250EA0**)((char*)pStatList + 0xE0);
    Mode_140250EA0*& pMode = pModeLocal;
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pRecord->nMinimum)
                nValue = pRecord->nMinimum << pRecord->nShift;
        }
    }
    return nValue;
}

}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int GetBase(D2UnitStrc*u,int stat){if(!u)return 0;auto row=sub_00000001400F94C0(u->version,stat);auto list=u->stats;if(!row)return 0;if(!list)return 0;return KnownBase::sub_0000000140250EA0(reinterpret_cast<KnownBase::StatList*>(list),stat<<16,reinterpret_cast<KnownBase::StatRecord*>(row));}
__forceinline int Value(D2UnitStrc*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=sub_00000001400F94C0(u->version,stat);if(!row)return 0;return Total(list,stat<<16,row);}
__forceinline void Add(D2UnitStrc*u,int stat,int delta){if(delta){D2_ASSERT(u);STATLIST_AddStat(u->version,u->stats,stat,delta,0);if(delta>0){StatIncrease event={u,stat,delta};Notify(reinterpret_cast<char*>(Events())+0x5C8,&event);}}}
__forceinline D2UnitStrc*PlayerFromClient(Client*c){D2_ASSERT(c);if(c->flags&1)return c->unit;if(!c->unit)return nullptr;auto u=sub_00000001403772D0(c->game,c->unitType,c->unitId);if(!u)c->unit=nullptr;return u;}
// New local cache bookkeeping: observed Game102 byte and exact provided Client lookup semantics, no networking implementation.
__forceinline void UpdateCache(D2GameStrc*g,D2UnitStrc*u){auto candidate=u;if(u){if(u->type==0){auto client=u->data->client;if(client){do{auto player=PlayerFromClient(client);if(player)candidate=player;client=client->next;}while(client);if(candidate!=u)return;}}}g->cachedLevel=static_cast<unsigned char>(GetBase(u,12));}
__forceinline CharRecord*Character(unsigned char v,int cls){auto tables=GetTables(v);if(cls<0)return nullptr;if(static_cast<unsigned long long>(cls)>=tables->count)return nullptr;return &tables->chars[cls];}
__forceinline void Sound(D2UnitStrc*u,unsigned short sound,D2UnitStrc*other){D2_ASSERT(u);u->sound=sound;u->soundUnit=other;sub_00000001402AA2B0(u);u->flags|=0x400;}
// Complete primary Common/UNITS/Units.cpp1187 RefreshInventory, including all nullable/flag branches.
__forceinline void RefreshInventory(D2UnitStrc*u,int set){if(set)sub_00000001402AA2B0(u);if(u){if(set)u->flagsEx|=1;else{u->flagsEx&=~1u;return;}}if(set&&u&&u->type==0)u->flagsEx|=2;}
// 0x1403ABA70
void sub_00000001403ABA70(D2GameStrc*g,D2UnitStrc*u){int cls;if(!u)cls=-1;else cls=u->cls;const int previous=GetBase(u,12);const int level=sub_0000000140241200(g->version,cls,Value(u,13));STATLIST_SetUnitStat(u,12,level,0);STATLIST_SetUnitStat(u,30,sub_0000000140241190(g->version,cls,level),0);const int gained=level-previous;if(gained>0){UpdateCache(g,u);auto row=Character(g->version,cls);if(!row)return;int life=GetBase(u,7)+((row->lifePerLevel*gained)<<6);STATLIST_SetUnitStat(u,7,life,0);int maxLife=Value(u,7);if(Value(u,6)>0)STATLIST_SetUnitStat(u,6,maxLife,0);int mana=GetBase(u,9)+((row->manaPerLevel*gained)<<6);STATLIST_SetUnitStat(u,9,mana,0);int maxMana=Value(u,9);STATLIST_SetUnitStat(u,8,maxMana,0);int stamina=GetBase(u,11)+((row->staminaPerLevel*gained)<<6);STATLIST_SetUnitStat(u,11,stamina,0);int maxStamina=Value(u,11);STATLIST_SetUnitStat(u,10,maxStamina,0);Add(u,4,row->statPerLevel*gained);Add(u,5,row->skillPerLevel*gained);Sound(u,2,u);sub_0000000140378EF0(g,sub_00000001403ABA60,u);sub_000000014031DD40(g,u);sub_000000014031BC80(g,u,0);RefreshInventory(u,1);g->info->Update(g->id,sub_0000000140281AC0(u),static_cast<unsigned short>(cls),static_cast<unsigned short>(level));}}
