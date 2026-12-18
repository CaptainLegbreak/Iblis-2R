// 0x00000001402EF4D0  DUNGEON_AllocDrlgDelete (D2MOO D2Dungeon.cpp, 1.14d 0x0061A270): queues a unit for removal
// from the room and flags the act. D2R allocates the node from the game allocator (no memory pool).
// mxl2012-d2r lists it in the corpse removal path ("0x2ef4d0 (room remove)").
// iblis: std:c++17

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct D2DrlgDeleteStrc
{
    int nUnitType;                                   // +0x00
    int nUnitGUID;                                   // +0x04
    D2DrlgDeleteStrc* pNext = nullptr;               // +0x08
};

struct D2DrlgActStrc
{
    char _unk0x00[0x88];
    int bHasPendingRoomDeletions;                    // +0x88
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x28];
    D2DrlgDeleteStrc* pDrlgDelete;                   // +0x28
    char _unk0x30[0x18];
    D2DrlgActStrc* pAct;                             // +0x48
};

struct D2AllocatorStrc
{
    virtual void V00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // +0x08
};

void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

// 0x00000001402EF4D0
void DUNGEON_AllocDrlgDelete(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId)
{
    if (pRoom)
    {
        sub_0000000140A20BB0();
        D2DrlgDeleteStrc* pDrlgDelete = new (sub_0000000140A20C80()->Alloc(0x10, 0x10)) D2DrlgDeleteStrc;
        pDrlgDelete->nUnitType = nUnitType;
        pDrlgDelete->nUnitGUID = nUnitId;
        pDrlgDelete->pNext = pRoom->pDrlgDelete;
        pRoom->pDrlgDelete = pDrlgDelete;
        pRoom->pAct->bHasPendingRoomDeletions = 1;
    }
}
