
// 0x14046CAD0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14046CAD0 { namespace {
struct Info_14046CAD0
{
    char unk0x00[0x20];
    int nMode;                      // 0x20
    int nValue;                     // 0x24
    unsigned char nLevel;           // 0x28
};

struct MonsterData_14046CAD0
{
    char unk0x00[0x38];
    Info_14046CAD0* pInfo;          // 0x38
};

struct Unit_14046CAD0
{
    int nUnitType;                  // 0x00
    char unk0x04[0x0C];
    MonsterData_14046CAD0* pMonsterData;   // 0x10
};

template <class T> inline const T& Min_14046CAD0(const T& a, const T& b) { return b < a ? b : a; }

inline Info_14046CAD0* GetInfo_14046CAD0(Unit_14046CAD0* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1)
        return nullptr;
    MonsterData_14046CAD0* pData = pUnit->pMonsterData;
    if (!pData)
        return nullptr;
    return pData->pInfo;
}

// 0x000000014046CAD0
__declspec(noinline) void sub_000000014046CAD0(Unit_14046CAD0* pUnit, int nValue, unsigned char nLevel, int nMode)
{
    Info_14046CAD0* pInfo = GetInfo_14046CAD0(pUnit);
    pInfo->nMode = 0;
    pInfo->nValue = 0;
    pInfo->nLevel = 0;
    if (nMode == 1)
        nMode = 7;
    pInfo = GetInfo_14046CAD0(pUnit);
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
__forceinline void call_14046CAD0(Unit* a0, int a1, unsigned char a2, int a3) { callee_14046CAD0::sub_000000014046CAD0((callee_14046CAD0::Unit_14046CAD0*)a0, a1, a2, a3); }
int sub_00000001403D54A0(Game*,Unit*,int,int,unsigned char,int,unsigned short); // 0x00000001403D54A0
// iblis: differs the same function, seen through the types this unit names
void sub_000000014046CB80(Game*,Unit*); // 0x000000014046CB80
// 0x000000014046CCC0
bool sub_000000014046CCC0(Game* pGame,Unit* pUnit,int nA,int nB,int nC,unsigned char bD,int nE,unsigned char bF,int nG)
{
 call_14046CAD0(pUnit,nE,bF,nG);
 if(sub_00000001403D54A0(pGame,pUnit,nA,nB,bD,nC,4)){sub_000000014046CB80(pGame,pUnit);return true;}return false;
}
