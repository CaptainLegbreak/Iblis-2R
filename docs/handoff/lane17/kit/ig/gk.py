"""gk.py: golem kit. The unit of the necromancer's golem casters with every callee body that gets the address of a local"""
import sys,re
sys.path.insert(0,'/home/user/v/st')
import bodies as B
ST='''#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2ActiveRoomStrc;
'''+B.PATHS+'''struct AiControl_@
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    char p3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
    char p70[0x10];
    int nMinion;                            // 0x80
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    AiControl_@* pAiControl;     // 0x38
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    char p20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct Client;
struct D2PlayerDataStrc
{
    char p00[0xF0];
    Client* pClient;                        // 0xF0
};
struct D2UnitDataStrc
{
    char p00[0x94];
    unsigned int nUserId;                   // 0x94
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    int mode;                               // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;
        D2PlayerDataStrc* pPlayerData;
        D2UnitDataStrc* pUnitData;
    };                                      // 0x010
    char p18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };                                      // 0x038
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p90[0x48];
    D2GameStrc* pGame;                      // 0x0D8
    char pE0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int dwNodeIndex;                        // 0x130
    char p134[0x14];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
'''+B.REC2('unsigned char')+'''struct DataTables_@
{
    char p0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_@
{
    DataTables_@* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_@ g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs the same records under the type names this unit uses
'''+B.RECS.replace('    signed char nSpawnMode;                 // 0x58\n','    signed char nSpawnMode;                 // 0x58\n    char p59[0x16B];\n    short n1C4;                             // 0x1C4\n')+'''struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C
};
struct AttachExtra
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    unsigned short n32;                     // 0x32
    int n34;                                // 0x34
    void* pExtra = nullptr;                 // 0x38
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2UnitStrc* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_@* pAiControl, int nAiState);   // 0x0000000140441530
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403AAEE0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int n5, int n6, int n7);   // 0x0000000140336780
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the game structure goes by one name in this unit
void Kill(void* pGame, void* pUnit, D2UnitStrc* pTarget, int nArg4);   // 0x0000000140399A60
// iblis: differs the third argument is a unit here, its bits are not cut to an int
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5, AttachExtra* pExtra);   // 0x0000000140363A00
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
'''
PR=B.PROTO.replace('nSkill, void* pUnused','nSkill, int nUnused')+'''static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);
static __declspec(noinline) void sub_00000001403B4C30(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit);
static __declspec(noinline) D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);
'''
GT='''
__forceinline DataTables_@* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

'''
b=open('/home/user/v/st/sub/1403B4C30.cpp').read()
C30=b[b.index("// 0x0000000140377260"):].replace("AttachArgs*","D2SummonArgStrc*").replace("pArgs->pTarget","pArgs->pOwner").replace("pArgs->nUnk24","pArgs->nPetType").replace("pArgs->nUnk28","pArgs->nPetMax").replace("\nvoid sub_00000001403B4C30","\nstatic void sub_00000001403B4C30")
b=open('/home/user/v/ig/sub/1403B4DD0.cpp').read()
DD0=b[b.index("inline int CheckState("):].replace("DATATBLS_GetDataTables(pUnit->nTableIndex)","GetTables(pUnit->tableIndex)").replace("\nD2UnitStrc* sub_00000001403B4DD0","\nstatic D2UnitStrc* sub_00000001403B4DD0").replace("AiControl_1403B4DD0","AiControl_@").replace("inline AiControl_@* GetAiControl(","inline AiControl_@* GetAiControl(")
def esc(t,va): return t.replace('@',va).replace('{||}','||').replace('{{','{ {').replace('}}','} }').replace('||','|\\\n|')
B6=B.B6880.replace('nSkill, void* pUnused','nSkill, int nUnused').replace('nSkill, pUnused,','nSkill, nUnused,')
XY2='''__forceinline int GetX(D2UnitStrc* pUnit)'''
def unit(va,body,noinl=False):
    g=B.B4750
    return esc(ST+PR+GT+B.XY+g+B6+C30+DD0,va)+"\n"+body.replace('@',va)
if __name__=='__main__':
    va,src,out=sys.argv[1:4]
    open(out,'w').write(unit(va,open(src).read()))
