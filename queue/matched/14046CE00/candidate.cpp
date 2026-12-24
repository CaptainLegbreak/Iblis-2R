#define IBLIS_NOINLINE __declspec(noinline)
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
static IBLIS_NOINLINE void sub_000000014046CAD0(Unit_14046CAD0* pUnit, int nValue, unsigned char nLevel, int nMode)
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

struct Game;
struct Unit;
void sub_000000014046CB80(Game*,Unit*); // 0x000000014046CB80
int AITACTICS_MoveToTarget(Game*,Unit*,void*,int,int,int,bool,unsigned short); // 0x00000001403D4A30
// Verified4B8710 exposed privately to model observed preservedR11; remaining callback signatures inferred from observed arguments.
// 0x000000014046CE00
bool sub_000000014046CE00(Game* game,Unit_14046CAD0* unit,void* value,int query,int,unsigned char level,int mode){
 sub_000000014046CAD0(unit,0,level,mode);
 if(AITACTICS_MoveToTarget(game,(Unit*)unit,value,query!=1?2:15,0,0,true,4)){sub_000000014046CB80(game,(Unit*)unit);return true;}
 return false;
}


