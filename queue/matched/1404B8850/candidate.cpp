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

static __declspec(noinline) void sub_00000001404B8710(Unit_1404B8710*,int,unsigned char,int);
// 0x00000001404B8710
static void sub_00000001404B8710(Unit_1404B8710* pUnit, int nValue, unsigned char nLevel, int nMode)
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

struct D2GameStrc;struct D2UnitStrc;struct Game;struct Unit;
int sub_000000014042C800(D2GameStrc*,D2UnitStrc*,int,int,int,int,unsigned char,unsigned short); // 0x000000014042C800
int sub_000000014042CB20(D2GameStrc*,D2UnitStrc*,int,int); // 0x000000014042CB20
void sub_00000001404B87C0(Game*,Unit*); // 0x00000001404B87C0
// Non-original names, real complete private noinline8710 helper independently checked atownVA toexpose preservedR11.
// 0x00000001404B8850
bool sub_00000001404B8850(D2GameStrc*game,D2UnitStrc*unit,int x,int y,int mode,int value,unsigned char level,int infoMode){sub_00000001404B8710(reinterpret_cast<Unit_1404B8710*>(unit),value,level,infoMode);int result;if(mode==1)result=sub_000000014042C800(game,unit,0,15,x,y,1,4);else result=sub_000000014042CB20(game,unit,x,y);if(result){sub_00000001404B87C0(reinterpret_cast<Game*>(game),reinterpret_cast<Unit*>(unit));return true;}return false;}

