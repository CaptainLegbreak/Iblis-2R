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

namespace
{
// 0x00000001404B8710
__declspec(noinline) void sub_00000001404B8710_impl(Unit_1404B8710* pUnit, int nValue, unsigned char nLevel, int nMode)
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
}

inline void sub_00000001404B8710(Unit_1404B8710* pUnit, int nValue, unsigned char nLevel, int nMode) { sub_00000001404B8710_impl(pUnit, nValue, nLevel, nMode); }

int sub_000000014042CC10(void* pGame, void* pTarget, int nX, int nY, unsigned char nMode, int nZero, short nFour);   // 0x000000014042CC10
struct Game;
struct Unit;
void sub_00000001404B87C0(Game* game, Unit* unit);   // 0x00000001404B87C0

// Prepares the target (0x1404B8710 with the last argument), then tries 0x14042CC10 at (nX, nY) with the sixth
// argument as its mode; on success finishes with 0x1404B87C0. True on success.
// 0x00000001404B89A0
bool sub_00000001404B89A0(void* pGame, void* pTarget, int nX, int nY, int nUnused5, unsigned char nMode, int nUnused7, unsigned char nFlag)
{
    sub_00000001404B8710((Unit_1404B8710*)pTarget, 0, nFlag, 0);
    if (sub_000000014042CC10(pGame, pTarget, nX, nY, nMode, 0, 4))
    {
        sub_00000001404B87C0((Game*)pGame, (Unit*)pTarget);
        return true;
    }
    return false;
}
