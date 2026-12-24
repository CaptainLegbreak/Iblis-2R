struct Info_14046CAD0
{
    char unk0x00[0x20];
    int nMode;                      // 0x20
    int nValue;                     // 0x24
    unsigned char nLevel;           // 0x28
};

struct MonsterData_14046CAD0
{
    char unk0x00[0x40];
    Info_14046CAD0* pInfo;          // 0x40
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

namespace
{
// 0x000000014046CAD0
__declspec(noinline) void sub_000000014046CAD0_impl(Unit_14046CAD0* pUnit, int nValue, unsigned char nLevel, int nMode)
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
}

inline void sub_000000014046CAD0(Unit_14046CAD0* pUnit, int nValue, unsigned char nLevel, int nMode) { sub_000000014046CAD0_impl(pUnit, nValue, nLevel, nMode); }

int sub_00000001403D4E40(void* pGame, void* pTarget, int nX, int nY, unsigned char nMode, int nZero, short nFour);   // 0x00000001403D4E40
struct Game;
struct Unit;
void sub_000000014046CB80(Game* game, Unit* unit);   // 0x000000014046CB80

// Prepares the target (0x14046CAD0 with the last argument), then tries 0x1403D4E40 at (nX, nY) with the sixth
// argument as its mode; on success finishes with 0x14046CB80. True on success.
// 0x000000014046CD60
bool sub_000000014046CD60(void* pGame, void* pTarget, int nX, int nY, int nUnused5, unsigned char nMode, int nUnused7, unsigned char nFlag)
{
    sub_000000014046CAD0((Unit_14046CAD0*)pTarget, 0, nFlag, 0);
    if (sub_00000001403D4E40(pGame, pTarget, nX, nY, nMode, 0, 4))
    {
        sub_000000014046CB80((Game*)pGame, (Unit*)pTarget);
        return true;
    }
    return false;
}
