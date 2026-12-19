#define IBLIS_NOINLINE __declspec(noinline)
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
static IBLIS_NOINLINE void sub_00000001404B8710(Unit_1404B8710* pUnit, int nValue, unsigned char nLevel, int nMode)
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

struct Game;
struct Unit;
void sub_00000001404B87C0(Game*,Unit*); // 0x00000001404B87C0
int sub_000000014042C800(Game*,Unit*,void*,int,int,int,bool,unsigned short); // 0x000000014042C800
// Verified4B8710 exposed privately to model observed preservedR11; remaining callback signatures inferred from observed arguments.
// 0x00000001404B8A40
bool sub_00000001404B8A40(Game* game,Unit_1404B8710* unit,void* value,int query,int,unsigned char level,int mode){
 sub_00000001404B8710(unit,0,level,mode);
 if(sub_000000014042C800(game,(Unit*)unit,value,query!=1?2:15,0,0,true,4)){sub_00000001404B87C0(game,(Unit*)unit);return true;}
 return false;
}


