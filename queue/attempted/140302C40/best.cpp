#include "D2Assert.h"
// FullprimaryOutDesr324 Act2Outdoor andcompleteinlinedhelpers PlaceVariants/TownTransition/Borders/3variantlists. WholeOutdoorGenerate Act2 branch independentlyproves2actualinputs.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Level;struct Coord{int x,y,w,h;};struct Orth{Level*pLevel;int nDirection,bPreset,bInit;Coord*pBox;Orth*pNext;};struct Outdoor{char p[0xB0];int nGridWidth,nGridHeight;char q[0x280];Orth*pRoomData;};struct Level{char p[0x18];Outdoor*pOutdoors;char q[0x1C4];Seed pSeed;char r[0xC];int eLevelId;};
struct Record{char p[0x3C];int dwFiles;char q[0x16C];};struct D2DataTablesStrc{char p[0x14D8];Record*records;U64 count;};struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline Record* GetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id>=0){auto*t=g_aDataTables[v].pDataTables;if(U64(id)<t->count)return &t->records[id];}return nullptr;}
// Complete independentlyexactMap451 LvlPrest getter/type (row1AC,files3C), includingrealversionassert; discardedreturn is presentinPRIMARYVariants, no artificialcall/uses.
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs fullprimaryOutdoors146/wholeactual7slotcallsprove dataset,Level,x,y,preset,picked,bool; old3slotcallbackviewspartialonly,nobody/backendimplementationchanged.
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// iblis: differs actual5slotSpawnPresetcurrentcaller/wholecalleeproof fixesflags15INSIDEbackend, datasetbyteoldervoid* view; all5actualinputsretained.
void sub_00000001402F4F10(unsigned char,Level*,int,int); // 0x00000001402F4F10
// iblis: differs complete AddAct124SecondaryBorder source/currentfour-slotcalls prove dataset/Level/direction/preset, olderopaqueOwner/void views samephysicalinputs.
void sub_00000001402F4A10(Level*); // 0x00000001402F4A10
void sub_00000001402F5850(unsigned char,Level*); // 0x00000001402F5850
void sub_00000001402F5A30(unsigned char,Level*); // 0x00000001402F5A30
void sub_00000001402F4700(unsigned char,Level*); // 0x00000001402F4700
void sub_0000000140302210(unsigned char,Level*); // 0x0000000140302210
void sub_00000001403022D0(unsigned char,Level*); // 0x00000001403022D0
void sub_0000000140302360(unsigned char,Level*); // 0x0000000140302360
void sub_0000000140302550(unsigned char,Level*); // 0x0000000140302550
void sub_0000000140302760(unsigned char,Level*); // 0x0000000140302760
void sub_0000000140302990(unsigned char,Level*); // 0x0000000140302990
void sub_0000000140302A30(unsigned char,Level*); // 0x0000000140302A30
inline U32 SEED_RollRandomNumber_Inline(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->low=U32(n);s->high=U32(n>>32);return U32(n);}
inline U32 SEED_RollLimitedRandomNumber_Inline(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return SEED_RollRandomNumber_Inline(s)%max;return SEED_RollRandomNumber_Inline(s)&(max-1);}
__forceinline void DRLGOUTDESR_PlacePresetVariants(const int* pLevelPrestIds, int nVariants, int bIterateFiles, unsigned char version,Level* pLevel)
{
    int nRand = SEED_RollLimitedRandomNumber_Inline(&pLevel->pSeed, nVariants);
    GetRecord(version,pLevelPrestIds[nRand]);

    for (int i = 0; i < nVariants; ++i)
    {
        if (bIterateFiles)
        {
            const int nFiles = GetRecord(version,pLevelPrestIds[nRand])->dwFiles;
            for (int nFile = 0; nFile < nFiles; ++nFile)
            {
                sub_00000001402F41E0(version,pLevel,pLevelPrestIds[nRand],nFile,0);
            }
        }
        else
        {
            sub_00000001402F41E0(version,pLevel,pLevelPrestIds[nRand],-1,0);
        }

        nRand = (nRand + 1) % nVariants;
    }
}

inline void DRLGOUTDESR_PlaceDesertTransitionToTown(unsigned char version,Level* pLevel)
{
    Orth* pTownRoomData = pLevel->pOutdoors->pRoomData;

    while (pTownRoomData && pTownRoomData->pLevel->eLevelId != 40)
    {
        pTownRoomData = pTownRoomData->pNext;
    }

    if (pTownRoomData)
    {
        if (pTownRoomData->nDirection == 3)
        {
            sub_00000001402F3BA0(version,pLevel, 0, pLevel->pOutdoors->nGridHeight - 1, 0x16B, -1, 0);
        }
        else
        {
            sub_00000001402F3BA0(version,pLevel, pLevel->pOutdoors->nGridWidth - 1, 0, 0x16A, -1, 0);
        }
    }
}

__forceinline void DRLGOUTDESR_PlaceBorders(unsigned char version,Level* pLevel)
{
    sub_00000001402F4F10(version,pLevel, 2, 0x16C);
    sub_00000001402F4F10(version,pLevel, 1, 0x16C);
    sub_00000001402F4F10(version,pLevel, 3, 0x16C);
}

__forceinline void DRLGOUTDESR_PlaceRockyWasteVariants(unsigned char version,Level*pLevel){const int ids[]={ 0x18B,0x19B,0x191,0x192,0x18F,0x18E,0x193 };DRLGOUTDESR_PlacePresetVariants(ids,7,0,version,pLevel);}
__forceinline void DRLGOUTDESR_PlaceFarOasisVariants(unsigned char version,Level*pLevel){const int ids[]={ 0x18C,0x18D };DRLGOUTDESR_PlacePresetVariants(ids,2,0,version,pLevel);}
__forceinline void DRLGOUTDESR_PlaceRuinsInLostCity(unsigned char version,Level*pLevel){const int ids[]={ 0x19D,0x198,0x199,0x19A };DRLGOUTDESR_PlacePresetVariants(ids,4,0,version,pLevel);}
// 0x0000000140302C40
void sub_0000000140302C40(unsigned char version,Level* pLevel)
{
    sub_00000001402F5850(version,pLevel);
    sub_00000001402F5A30(version,pLevel);

    switch (pLevel->eLevelId)
    {
    case 41:
        DRLGOUTDESR_PlaceDesertTransitionToTown(version,pLevel);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_00000001403022D0(version,pLevel);
        sub_00000001402F4A10(pLevel);
        DRLGOUTDESR_PlaceRockyWasteVariants(version,pLevel);
        break;

    case 42:
        sub_0000000140302210(version,pLevel);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_00000001403022D0(version,pLevel);
        sub_00000001402F4700(version,pLevel);
        sub_00000001402F4A10(pLevel);
        sub_0000000140302360(version,pLevel);
        break;

    case 43:
        sub_0000000140302210(version,pLevel);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_00000001403022D0(version,pLevel);
        DRLGOUTDESR_PlaceFarOasisVariants(version,pLevel);
        sub_00000001402F4700(version,pLevel);
        sub_00000001402F4A10(pLevel);
        sub_0000000140302550(version,pLevel);
        break;

    case 44:
        sub_0000000140302210(version,pLevel);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_00000001403022D0(version,pLevel);
        DRLGOUTDESR_PlaceRuinsInLostCity(version,pLevel);
        sub_00000001402F4700(version,pLevel);
        sub_00000001402F4A10(pLevel);
        sub_0000000140302760(version,pLevel);
        break;

    case 45:
        sub_00000001403022D0(version,pLevel);
        break;

    case 46:
        sub_0000000140302990(version,pLevel);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_00000001402F4A10(pLevel);
        sub_0000000140302A30(version,pLevel);
        break;

    case 134:
        sub_00000001402F3BA0(version,pLevel, 4, 4, 0x18A, -1, 0);
        DRLGOUTDESR_PlaceBorders(version,pLevel);
        sub_0000000140302A30(version,pLevel);
        sub_00000001402F4A10(pLevel);
        break;

    default:
        return;
    }
}



