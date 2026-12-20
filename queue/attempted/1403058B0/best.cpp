#include "D2Assert.h"
// Fullprimary OutJung39 BuildJungle, sourcepositiveviafullOutdoorGenerateAct3. Modernthreeasserts/LevelDef156 andallsevenSpawnEx inputs retained.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Drlg{char p[0x830];unsigned char nDifficulty;};struct Level{char p[0x1C8];Drlg*pDrlg;int nJungleDefs;int*pnJungleDefs;int nLevelType;Seed pSeed;char q[0xC];int eLevelId;};struct Record{char p[0xC];int dwSizeX[3],dwSizeY[3];char q[0x78];};struct Tables{char p[0x1488];int count;char q[0x34];Record*rows;};
struct D2DataTablesStrc;struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused08;};extern D2DataTablesSlotStrc g_0000000141E14C40[4]; // 0x0000000141E14C40
// Complete alreadyverified2A06A0 inline body, actualrecord fields remain typed; no source/body parity claim for newhelper.
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return (Tables*)g_0000000141E14C40[v].pDataTables;}
inline Record* GetRecord(unsigned char v,int id){if(id>=0){Tables*t=GetTables(v);if(id<t->count)return &t->rows[id];}return nullptr;}
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs completeprimaryOutdoors146 andactualseven-slotowncalls prove dataset,Level,x,y,preset,picked,bool; olderthree-slotcallbackviews partialonly, no backendbody changed.
extern const int g_00000001417313C0[18]={0,1,2,1,0,2,0,2,1,1,2,0,2,0,1,2,1,0}; // 0x00000001417313C0
extern const int g_00000001417313B0[3]={0,10,20}; // 0x00000001417313B0
inline U64 Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return n;}
inline U32 Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return U32(Roll(s))%max;return Roll(s)&(max-1);}
// 0x00000001403058B0
void sub_00000001403058B0(unsigned char version,Level* ptDrlgLevel)
{
    switch (ptDrlgLevel->eLevelId)
    {
    case 76:
    case 77:
    case 78:
    {
        Record* pLevelDefBin = GetRecord(version,76);
        const int nSizeX = pLevelDefBin->dwSizeX[ptDrlgLevel->pDrlg->nDifficulty] / 32;
        const int nSizeY = pLevelDefBin->dwSizeY[ptDrlgLevel->pDrlg->nDifficulty] / 32;
        int nDefId = 0;

        const int nRand = Limited(&ptDrlgLevel->pSeed, 4 * (ptDrlgLevel->nJungleDefs == 3) + 2);
        int nFileIndex = 0;

        D2_ASSERT(ptDrlgLevel->pnJungleDefs);

        for (int i = 0; i < nSizeY; ++i)
        {
            if (ptDrlgLevel->eLevelId == 76 && i == nSizeY - 1)
            {
                sub_00000001402F3BA0(version,ptDrlgLevel, 0, 4 * i, 573, ptDrlgLevel->pnJungleDefs[nSizeX * nSizeY - 1] == 0, 0);
                nDefId += 2;
            }
            else if (ptDrlgLevel->eLevelId == 78 && i == 0)
            {
                sub_00000001402F3BA0(version,ptDrlgLevel, 0, 0, 574, ptDrlgLevel->pnJungleDefs[1] == 0, 0);
                nDefId += 2;
            }
            else
            {
                for (int j = 0; j < nSizeX; ++j)
                {
                    int nJungleDef = ptDrlgLevel->pnJungleDefs[nDefId++];
                    int nPickedFile = -1;
                    if (nJungleDef > 574)
                    {
                        D2_ASSERT(nFileIndex < 3);

                        nJungleDef += g_00000001417313B0[ptDrlgLevel->eLevelId - 76];
                        nPickedFile = g_00000001417313C0[nFileIndex + 3 * nRand];
                        ++nFileIndex;
                    }

                    if (nJungleDef)
                    {
                        sub_00000001402F3BA0(version,ptDrlgLevel, 4 * j, 4 * i, nJungleDef, nPickedFile, 0);
                    }
                }
            }
        }
        break;
    }
    }
}



