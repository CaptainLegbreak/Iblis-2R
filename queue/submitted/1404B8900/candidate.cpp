
// 0x1404B8710's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1404B8710 { namespace {
struct Info_1404B8710
{
    char unk0x00[0x20];
    int nMode;                      // 0x20
    int nValue;                     // 0x24
    unsigned char nLevel;           // 0x28
};

struct MonsterData_1404B8710
{
    char unk0x00[0x40];
    Info_1404B8710* pInfo;          // 0x40
};

struct Unit_1404B8710
{
    int nUnitType;                  // 0x00
    char unk0x04[0x0C];
    MonsterData_1404B8710* pMonsterData;   // 0x10
};

template <class T> inline const T& Min_1404B8710(const T& a, const T& b) { return b < a ? b : a; }

inline Info_1404B8710* GetInfo_1404B8710(Unit_1404B8710* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1)
        return nullptr;
    MonsterData_1404B8710* pData = pUnit->pMonsterData;
    if (!pData)
        return nullptr;
    return pData->pInfo;
}

// 0x00000001404B8710
__declspec(noinline) void sub_00000001404B8710(Unit_1404B8710* pUnit, int nValue, unsigned char nLevel, int nMode)
{
    Info_1404B8710* pInfo = GetInfo_1404B8710(pUnit);
    pInfo->nMode = 0;
    pInfo->nValue = 0;
    pInfo->nLevel = 0;
    if (nMode == 1)
        nMode = 7;
    pInfo = GetInfo_1404B8710(pUnit);
    if (nMode)
        pInfo->nMode = nMode;
    if (nValue)
        pInfo->nValue = nValue;
    if (nLevel)
        {
            int n = nLevel;
            pInfo->nLevel = (unsigned char)(n < 0x4E ? n : 0x4D);
        }
}
} }
struct Game;struct Unit;
__forceinline void call_1404B8710(Unit* a0, int a1, unsigned char a2, int a3) { callee_1404B8710::sub_00000001404B8710((callee_1404B8710::Unit_1404B8710*)a0, a1, a2, a3); }
int sub_000000014042D270(Game*,Unit*,int,int,unsigned char,int,unsigned short); // 0x000000014042D270
// iblis: differs the same function, seen through the types this unit names
void sub_00000001404B87C0(Game*,Unit*); // 0x00000001404B87C0
// 0x00000001404B8900
bool sub_00000001404B8900(Game* pGame,Unit* pUnit,int nA,int nB,int nC,unsigned char bD,int nE,unsigned char bF,int nG)
{
 call_1404B8710(pUnit,nE,bF,nG);
 if(sub_000000014042D270(pGame,pUnit,nA,nB,bD,nC,4)){sub_00000001404B87C0(pGame,pUnit);return true;}return false;
}
