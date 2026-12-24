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

static __declspec(noinline) void sub_000000014046CAD0(Unit_14046CAD0*,int,unsigned char,int);
// 0x000000014046CAD0
static void sub_000000014046CAD0(Unit_14046CAD0* pUnit, int nValue, unsigned char nLevel, int nMode)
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

struct D2GameStrc;struct D2UnitStrc;struct Game;struct Unit;
int AITACTICS_MoveToTarget(D2GameStrc*,D2UnitStrc*,int,int,int,int,unsigned char,unsigned short); // 0x00000001403D4A30
int sub_00000001403D4D50(D2GameStrc*,D2UnitStrc*,int,int); // 0x00000001403D4D50
void sub_000000014046CB80(Game*,Unit*); // 0x000000014046CB80
// Non-original names, real complete private noinline8710 helper independently checked atownVA toexpose preservedR11.
// 0x000000014046CC10
bool sub_000000014046CC10(D2GameStrc*game,D2UnitStrc*unit,int x,int y,int mode,int value,unsigned char level,int infoMode){sub_000000014046CAD0(reinterpret_cast<Unit_14046CAD0*>(unit),value,level,infoMode);int result;if(mode==1)result=AITACTICS_MoveToTarget(game,unit,0,15,x,y,1,4);else result=sub_00000001403D4D50(game,unit,x,y);if(result){sub_000000014046CB80(reinterpret_cast<Game*>(game),reinterpret_cast<Unit*>(unit));return true;}return false;}

