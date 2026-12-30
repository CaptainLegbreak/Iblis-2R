#include "D2Assert.h"
#include <new>

struct D2UnitStrc;
struct D2GameStrc;
struct D2AiControlStrc
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char p00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x148];
    D2UnitStrc* pRoomNext;                      // 0x160
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char p08[0x38];
    unsigned int nNumRooms;                    // 0x40
    char p44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

typedef void* (*Find_1403BC5D0)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, void* pArg);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void* sub_00000001403BC240(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind);   // 0x00000001403BC240
// iblis: differs the same object under the type this unit uses
void* sub_00000001403BC3D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind);   // 0x00000001403BC3D0
void sub_00000001403BC590(D2UnitStrc* pMinion, Find_1403BC5D0 pfnFind, D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, void** ppResult);   // 0x00000001403BC590
// iblis: differs the same object under the type this unit uses
extern void* const g_0000000141646720[];   // 0x0000000141646720

// How each kind of search goes through the units, and what it looks for.
struct AiFind_1403BC5D0
{
    int nMode;                              // 0x00
    Find_1403BC5D0 pfnFind;                 // 0x08
};
extern const AiFind_1403BC5D0 g_0000000141646750[];   // 0x0000000141646750

// A bound call kept in a callable: the function, and the arguments that stand for its parameters.
struct Placeholder
{
};
struct A0 { void** ppResult; };
struct A1 : A0 { void* pArg; };
struct A2 : A1 { D2UnitStrc* pUnit; };
struct A3 : A2 { D2GameStrc* pGame; };
struct A4 : A3 { Find_1403BC5D0 pfnFind; };
struct BoundArgs : A4 { Placeholder tMinion; };
typedef void (*Each_1403BC5D0)(D2UnitStrc* pMinion, Find_1403BC5D0 pfnFind, D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, void** ppResult);
struct MinionBind
{
    MinionBind() {}
    MinionBind(MinionBind&& t) : pfFunction(t.pfFunction), tArgs(static_cast<BoundArgs&&>(t.tArgs)) {}
    MinionBind(const MinionBind& t) : pfFunction(t.pfFunction), tArgs(t.tArgs) { } 
    Each_1403BC5D0 pfFunction;              // 0x00
    BoundArgs tArgs;                        // 0x08
};
struct MinionCallable
{
    void* const* pVTable;                   // 0x00
    MinionBind tBind;                       // 0x08

    MinionCallable(const MinionBind& tFrom) : tBind(tFrom)
    {
        pVTable = g_0000000141646720;
    }
};
struct MinionFunction
{
    unsigned long long nObject;             // 0x00
    unsigned long long n08, n10, n18, n20;

    MinionFunction(MinionBind&& tFrom)
    {
        nObject = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(MinionCallable), 16);
        if (pMemory != this)
            nObject = (unsigned long long)pMemory | 1;
        new (pMemory) MinionCallable(tFrom);
    }
    MinionFunction(const MinionFunction& tFrom);
    ~MinionFunction();
};
void sub_00000001402EF4D0(D2UnitStrc* pUnit, MinionFunction tFunction);   // 0x00000001402EF4D0
// iblis: differs the callable goes by value and the callee destroys it: the order of the setup and of the cold blocks shows it

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline D2AiControlStrc* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline D2UnitStrc* GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pControl = GetAiControl(pUnit);
    if (pControl && pControl->pGame)
        return sub_000000014032BC80(pControl->pGame, pControl->dwOwnerTypeEx, pControl->dwOwnerGUIDEx);
    return nullptr;
}

inline D2UnitStrc* GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

inline D2UnitStrc* GetNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

inline void* FindUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return nullptr;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2UnitStrc* pOther = GetFirstUnit(ppRooms[i]);
        while (pOther)
        {
            void* pResult = pfnFind(pGame, pUnit, pOther, pArg);
            if (pResult)
                return pResult;
            pOther = GetNext(pOther);
        }
    }
    return nullptr;

}

inline void* FindMinion(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind)
{
    D2UnitStrc* pOwner = GetMinionOwner(pUnit);
    if (!pOwner)
        return nullptr;
    if (pOwner->dwUnitType != 1)
        return nullptr;
    void* pResult = nullptr;
    MinionBind tBind;
    tBind.pfFunction = sub_00000001403BC590;
    tBind.tArgs.ppResult = &pResult;
    tBind.tArgs.pArg = pArg;
    tBind.tArgs.pUnit = pUnit;
    tBind.tArgs.pGame = pGame;
    tBind.tArgs.pfnFind = pfnFind;
    sub_00000001402EF4D0(pOwner, MinionFunction(static_cast<MinionBind&&>(tBind)));
    return pResult;
}

inline void* FindUnit2(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom)
    {
        const unsigned int nNumRooms = pRoom->nNumRooms;
        D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
        for (unsigned int i = 0; i < nNumRooms; ++i)
        {
            for (D2UnitStrc* pOther = GetFirstUnit(ppRooms[i]); pOther; pOther = GetNext(pOther))
            {
                void* pResult = pfnFind(pGame, pUnit, pOther, pArg);
                if (pResult)
                    return pResult;
            }
        }
    }
    return nullptr;
}

// Looks for a unit the way the kind of search asks for: among the players, all units outside towns, the monster's fellow
// minions or everything near by.
// 0x00000001403BC5D0
void* sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Find_1403BC5D0 pfnFind, int nFindType)
{
    const AiFind_1403BC5D0* pFind = &g_0000000141646750[nFindType];
    const int nMode = pFind->nMode;
    if (pFind->pfnFind)
        pfnFind = pFind->pfnFind;
    if (!pfnFind)
        return nullptr;
    switch (nMode)
    {
    case 1:
        return sub_00000001403BC240(pGame, pUnit, pArg, pfnFind);
    case 2:
        return sub_00000001403BC3D0(pGame, pUnit, pArg, pfnFind);
    case 3:
        return FindMinion(pGame, pUnit, pArg, pfnFind);
    default:
        return FindUnit(pGame, pUnit, pArg, pfnFind);
    }
}
