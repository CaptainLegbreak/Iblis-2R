import os
VA=os.environ['VA_']; LIMIT=2500
if VA=='1404B4090':
    HEAD='''#include "D2Assert.h"
struct D2MonsterDataStrc
{
    char unk0x00[0x74];
    int nOwnerIndex;                        // 0x74
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
};
struct D2MonRegDataStrc
{
    short nMonHcIdx;                        // 0x00
    char unk0x02[0x34 - 0x02];
};
struct D2MonsterRegionStrc
{
    char unk0x00[0x1C];
    unsigned char nMonCount;                // 0x1C
    char unk0x1D[0x20 - 0x1D];
    D2MonRegDataStrc pMonData[13];          // 0x20
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x1D0 - 0x107];
    D2MonsterRegionStrc* pMonReg[256];      // 0x1D0
};
struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Record_14006CAE0
{
    char unk0x00[0x3E];
    unsigned char nFlags3E;                 // 0x3E
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
'''
    BODY='''inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nId)
{
@VM@
}
__forceinline Record_14006CAE0* DATATBLS_GetMonStatsTxtRecord(unsigned char nVersion, int nId)
{
    if (nId < 0 || nId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)
        return nullptr;
    return sub_000000014006CAE0(nVersion, nId);
}
__forceinline int MONSTERS_HasFlag20(unsigned char nVersion, int nId)
{
    Record_14006CAE0* pRecord = DATATBLS_GetMonStatsTxtRecord(nVersion, nId);
@HF@
}
inline D2MonsterRegionStrc* GetRegion(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
@GR@
}
inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)
{
    D2_ASSERT(pUnit);
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(&pUnit->pSeed) % (unsigned int)nMax;
    return SEED_Roll(&pUnit->pSeed) & (nMax - 1);
}
// Picks which monster to raise: a random one of the unit's area that may be raised, else the first such, else class 496.
// @VA@
@RT@ Do(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pMonsterId)
{
    *pMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, 453);
    D2MonsterRegionStrc* pMonsterRegion = GetRegion(pGame, pUnit);
    const int nIndex = AI_RollLimited(pUnit, pMonsterRegion->nMonCount);
    @ID@ = pMonsterRegion->pMonData[nIndex].nMonHcIdx;
    if (MONSTERS_HasFlag20(pGame->nVersion, nMonsterId))
    {
        *pMonsterId = nMonsterId;
        return 1;
    }
    for (int i = 0; i < pMonsterRegion->nMonCount; ++i)
    {
        @ID2@ = pMonsterRegion->pMonData[i].nMonHcIdx;
        if (MONSTERS_HasFlag20(pGame->nVersion, @NN@))
        {
            *pMonsterId = @NN@;
            return 1;
        }
    }
    *pMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, 496);
    return 1;
}
'''
    AX=dict(VM=['    if (nId < 0 || nId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)\n        return -1;\n    return nId;','    return nId >= 0 && nId < DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount ? nId : -1;'],
     HF=['    if (!pRecord)\n        return 0;\n    return pRecord->nFlags3E & 0x20;','    return pRecord ? pRecord->nFlags3E & 0x20 : 0;','    return pRecord && (pRecord->nFlags3E & 0x20);'],
     GR=['    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)\n        return pGame->pMonReg[pUnit->pMonsterData->nOwnerIndex];\n    return pGame->pMonReg[0];','    int nLevelId = 0;\n    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)\n        nLevelId = pUnit->pMonsterData->nOwnerIndex;\n    return pGame->pMonReg[nLevelId];','    D2MonsterDataStrc* pMonsterData = pUnit && pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;\n    return pGame->pMonReg[pMonsterData ? pMonsterData->nOwnerIndex : 0];'],
     RT=['bool'],ID=['const int nMonsterId','int nMonsterId'],ID2=['const int nId','nMonsterId'],NN=['nId','nMonsterId'])
    KEEP=lambda c:c['ID2']==c['NN'] and (c['ID2']==0 or c['ID']==1)
if VA=='14048FC40':
    HEAD='''#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct D2DrlgCoordStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2DrlgCoordStrc tCoords;                // 0x80
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001402993D0(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001402993D0
int sub_000000014037DAF0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, @AT@ nIndex);   // 0x000000014037DAF0
'''
    HEAD=HEAD.replace('@AT@',os.environ.get('AT_','short'))
    BODY='''inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}
// Tries up to three rooms' lengths behind the unit's direction for a place to send its effect.
// @VA@
int Do(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
@X@
}
'''
    P='''    int nDirX = 0;
    int nDirY = 0;
    sub_00000001402993D0(pUnit, &nDirX, &nDirY);
    nDirX = -nDirX;
    nDirY = -nDirY;
    const int nIndex = UNITS_GetClassId(pUnit) - 19;
'''
    Lp=['''    for (int i = 0; i < 3 && !nResult; ++i)
    {
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
    }
    return nResult;''','''    for (int i = 0; !nResult && i < 3; ++i)
    {
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
    }
    return nResult;''']
    DD=['    const D2DrlgCoordStrc tCoords = pRoom->tCoords;\n    int nX = tCoords.nSubtileX;\n    int nY = tCoords.nSubtileY;\n','    D2DrlgCoordStrc tCoords = pRoom->tCoords;\n    int nX = tCoords.nSubtileX;\n    int nY = tCoords.nSubtileY;\n']
    AX=dict(X=[a+b for a in [DD[0]+'    int nResult = 0;\n'+P,'    int nResult = 0;\n'+DD[0]+P,P.replace('    const int nIndex','    int nResult = 0;\n    const int nIndex').replace('    int nDirX = 0;',DD[0]+'    int nDirX = 0;'),'    int nResult = 0;\n'+DD[0]+P.replace('const int nIndex','const short nIndex'),'    D2DrlgCoordStrc tCoords = pRoom->tCoords;\n    int nResult = 0;\n'+P] for b in Lp])
    for i in (8,9): AX['X'][i]=AX['X'][i].replace('nX, nY','tCoords.nSubtileX, tCoords.nSubtileY').replace('nX +=','tCoords.nSubtileX +=').replace('nY +=','tCoords.nSubtileY +=')
if VA=='1404B4090':
    i=BODY.index('inline unsigned int SEED_Roll'); j=BODY.index('// Picks which')
    BODY=BODY[:i]+'@RL@'+BODY[j:]
    E1=['0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed']
    A1='    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n';A2='    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n'
    RL=[]
    for a in (0,1):
     for st in (A1+A2,A2+A1):
      for c in ('(nMax - 1) & nMax','nMax & (nMax - 1)'):
       for tp in ('int','unsigned int'):
        RL.append('inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    unsigned long long nSeed = %s;\n%s    return (unsigned int)nSeed;\n}\n'%(E1[0],st)+'inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, %s nMax)\n{\n%s    if (%s)\n        return 0;\n    if (%s)\n        return AI_RollUnitSeed(pUnit) %% (unsigned int)nMax;\n    return AI_RollUnitSeed(pUnit) & (nMax - 1);\n}\n'%(tp,'    D2_ASSERT(pUnit);\n' if a==0 else '','nMax <= 0' if tp=='int' else '!nMax',c))
    for k in range(8,16): RL[k]=RL[k].replace('inline unsigned int AI_RollLimited(','inline unsigned int AI_RollLimited2(')+'inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)\n{\n    D2_ASSERT(pUnit);\n    return AI_RollLimited2(pUnit, nMax);\n}\n'
    AX['RL']=RL; AX['VM']=AX['VM'][1:]; AX['HF']=AX['HF'][:2]; AX['GR']=AX['GR'][1:]
if VA=='14048FC40':
    HEAD=HEAD.replace('    return pRoom','    return pRoom')+'''
inline D2DrlgCoordStrc GetCoords(D2ActiveRoomStrc* pRoom) { return pRoom->tCoords; }
inline void CopyCoords(D2ActiveRoomStrc* pRoom, D2DrlgCoordStrc* pCoords) { *pCoords = pRoom->tCoords; }
inline D2DrlgCoordStrc GetCoords2(D2ActiveRoomStrc* pRoom) { D2DrlgCoordStrc t; CopyCoords(pRoom, &t); return t; }
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}
'''
    BODY=BODY[BODY.index('// Tries'):]
    BODY=BODY.replace('@X@','''@CO@
@XY@    int nResult = 0;
    int nDirX = 0;
    int nDirY = 0;
    sub_00000001402993D0(pUnit, &nDirX, &nDirY);
    nDirX = -nDirX;
    nDirY = -nDirY;
    const @IT@ nIndex = UNITS_GetClassId(pUnit) - 19;
@LP@''')
    AX=dict(CO=['    D2DrlgCoordStrc tCoords = pRoom->tCoords;','    D2DrlgCoordStrc tCoords = GetCoords(pRoom);','    D2DrlgCoordStrc tCoords;\n    CopyCoords(pRoom, &tCoords);','    D2DrlgCoordStrc tCoords = GetCoords2(pRoom);','    D2DrlgCoordStrc tCoords;\n    tCoords = GetCoords(pRoom);'],
     XY=['    int nX = tCoords.nSubtileX;\n    int nY = tCoords.nSubtileY;\n',''],IT=['int','short'],
     LP=['''    for (int i = 0; i < 3 && !nResult; ++i)
    {
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
    }
    return nResult;''','''    int i = 0;
    do
    {
        if (i >= 3)
            break;
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
        ++i;
    } while (!nResult);
    return nResult;''','''    for (int i = 0; !nResult && i < 3; ++i)
    {
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
    }
    return nResult;''','''    int i = 0;
    while (!nResult)
    {
        if (i >= 3)
            break;
        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
        nResult = sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex);
        ++i;
    }
    return nResult;'''])
    AX['LP']=AX['LP']+[x.replace('nX','tCoords.nSubtileX').replace('nY','tCoords.nSubtileY') for x in AX['LP']]
    KEEP=lambda c:(c['LP']>=4)==(c['XY']==1)
if VA=='1404B4090':
    AX['RL']=AX['RL'][:1]+AX['RL'][4:5]+AX['RL'][8:9]
    AX['CA']=['    const int nIndex = AI_RollLimited(pUnit, pMonsterRegion->nMonCount);','    D2_ASSERT(pUnit);\n    const int nIndex = AI_RollLimited(pUnit, pMonsterRegion->nMonCount);','    const int nMonCount = pMonsterRegion->nMonCount;\n    const int nIndex = AI_RollLimited(pUnit, nMonCount);','    const int nIndex = RollRegion(pUnit, pMonsterRegion);']
    BODY=BODY.replace(AX['CA'][0],'@CA@').replace('// Picks which','''inline unsigned int RollRegion(D2UnitStrc* pUnit, D2MonsterRegionStrc* pMonsterRegion)
{
    D2_ASSERT(pUnit);
    return AI_RollLimited(pUnit, pMonsterRegion->nMonCount);
}
// Picks which''')
    AX['RL']+=[AX['RL'][0].replace('    D2_ASSERT(pUnit);\n','')]
if VA=='14048FC40':
    HEAD=HEAD.replace('''    int nSubtileHeight;                     // 0x0C
''','''    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
''')
if VA=='14048FC40':
    i=HEAD.index('inline int UNITS_GetClassId'); HEAD=HEAD[:i]
    BODY='inline @CT@ UNITS_GetClassId(D2UnitStrc* pUnit)\n{\n@CI@\n}\n'+BODY
    AX['CT']=['int','unsigned int']
    AX['CI']=['    int nClassId = -1;\n    if (pUnit)\n        nClassId = pUnit->dwClassId;\n    return nClassId;','    return pUnit ? pUnit->dwClassId : -1;','    return !pUnit ? -1 : pUnit->dwClassId;','    if (!pUnit)\n        return -1;\n    return pUnit->dwClassId;','    if (pUnit)\n        return pUnit->dwClassId;\n    return -1;']
    BODY=BODY.replace('    int nResult = 0;\n    int nDirX','@R1@    int nDirX').replace('    const @IT@','@R2@    const @IT@')
    AX['R1']=['    int nResult = 0;\n','']; AX['R2']=['','    int nResult = 0;\n']
    BODY=BODY.replace('const @IT@ nIndex = UNITS_GetClassId(pUnit) - 19;','@IX@')
    AX['IX']=['const int nIndex = UNITS_GetClassId(pUnit) - 19;','const short nIndex = UNITS_GetClassId(pUnit) - 19;','short nIndex = (short)UNITS_GetClassId(pUnit);\n    nIndex -= 19;','const short nClassId = (short)UNITS_GetClassId(pUnit);\n    const int nIndex = nClassId - 19;']
    del AX['IT']; AX['CO']=AX['CO'][:2]
    KEEP=lambda c:(c['LP']>=4)==(c['XY']==1) and c['R1']==c['R2']
if VA=='14048FC40':
    AX['CT']=AX['CT'][1:]; AX['CI']=AX['CI'][3:4]; AX['IX']=AX['IX'][1:2]; AX['CO']=AX['CO'][:1]
    AX['R1']=AX['R1'][:1]; AX['R2']=AX['R2'][:1]
    st='''        nX += nDirX * tCoords.nSubtileWidth;
        nY += nDirY * tCoords.nSubtileHeight;
'''
    c='sub_000000014037DAF0(pGame, pRoom, nX, nY, nIndex)'
    AX['XY']=['    int nX = tCoords.nSubtileX;\n    int nY = tCoords.nSubtileY;\n','    int nY = tCoords.nSubtileY;\n    int nX = tCoords.nSubtileX;\n','    unsigned int nX = tCoords.nSubtileX;\n    unsigned int nY = tCoords.nSubtileY;\n','    int nX = tCoords.nSubtileX, nWidth = tCoords.nSubtileWidth, nHeight = tCoords.nSubtileHeight;\n    int nY = tCoords.nSubtileY;\n']
    AX['LP']=['    int i = 0;\n    do\n    {\n        if (i >= 3)\n            break;\n'+st+'        nResult = %s;\n        ++i;\n    } while (!nResult);\n    return nResult;'%c,
     '    for (int i = 0; i < 3; ++i)\n    {\n'+st+'        nResult = %s;\n        if (nResult)\n            break;\n    }\n    return nResult;'%c,
     '    for (int i = 0; i < 3; ++i)\n    {\n'+st+'        nResult = %s;\n        if (nResult)\n            return nResult;\n    }\n    return nResult;'%c,
     '    int i = 0;\n    do\n    {\n        if (i >= 3)\n            break;\n        ++i;\n'+st+'        nResult = %s;\n    } while (!nResult);\n    return nResult;'%c,
     '    int i = 0;\n    do\n    {\n        if (i >= 3)\n            return nResult;\n'+st+'        nResult = %s;\n        ++i;\n    } while (!nResult);\n    return nResult;'%c,
     '    int i = 0;\n    do\n    {\n        if (i++ >= 3)\n            break;\n'+st+'        nResult = %s;\n    } while (!nResult);\n    return nResult;'%c,
     '    int i = 0;\nnext:\n    if (i < 3)\n    {\n'+st+'        nResult = %s;\n        ++i;\n        if (!nResult)\n            goto next;\n    }\n    return nResult;'%c,
     '    int i = 0;\n    while (i < 3)\n    {\n'+st+'        nResult = %s;\n        ++i;\n        if (!nResult)\n            continue;\n        break;\n    }\n    return nResult;'%c]
    AX['LP']+=[x.replace(st,'''        nX = nX + nDirX * tCoords.nSubtileWidth;
        nY = nY + nDirY * tCoords.nSubtileHeight;
''') for x in AX['LP'][:1]]
    AX['LP']+=[x.replace('nDirX * tCoords.nSubtileWidth','tCoords.nSubtileWidth * nDirX').replace('nDirY * tCoords.nSubtileHeight','tCoords.nSubtileHeight * nDirY') for x in AX['LP'][:1]]
    KEEP=lambda c:1
