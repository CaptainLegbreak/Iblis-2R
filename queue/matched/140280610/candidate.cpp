struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline Allocator* GetAllocator()
{
    sub_000000014075F1C0();
    return (Allocator*)((char*)&allocator);
}
inline void FreePool(void* pMemory)
{
    Allocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Room;
struct Warp
{
    char unk0x00[0x08];
    Warp* pNext;                        // 0x08
};
struct Orth
{
    Room* pRoom;                            // 0x00
    char unk0x08[0x08];
    int nKind;                              // 0x10
    char unk0x14[0x20 - 0x14];
    Orth* pNext;                            // 0x20
};
struct RoomData
{
    char unk0x00[0x1D8];
    void* pCells;                           // 0x1D8
};
struct PresetUnit
{
    char unk0x00[0x10];
    PresetUnit* pNext;                      // 0x10
};
struct Level
{
    char unk0x00[0x08];
    int nRooms;                             // 0x08
    Room* pFirstRoom;                       // 0x10
};
struct RoomArray
{
    Room** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    void clear() { nCount = 0; }
    ~RoomArray()
    {
        if (nCapacity >= 0)
        {
            Room** pMemory = pData;
            ((Allocator*)sub_0000000140B3AC60())->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Room
{
    Orth* orth;                             // 0x00
    char unk0x08[0x08];
    RoomArray tNear;                        // 0x10
    char unk0x28[0x40 - 0x28];
    RoomData* pData;                        // 0x40
    Room* next;                             // 0x48
    char unk0x50[0x74 - 0x50];
    int nKind;                              // 0x74
    Warp* warps;                        // 0x78
    char unk0x80[0x90 - 0x80];
    Level* level;                           // 0x90
    PresetUnit* pPresetUnits;               // 0x98
};

struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
struct D2DrlgRoomStrc;
__declspec(noalias) void sub_00000001402A3E80(void* pRooms, D2DrlgRoomStrc** ppRoom);   // 0x00000001402A3E80
void sub_00000001402A1AE0(Room* room);   // 0x00000001402A1AE0
struct Owner;
void sub_00000001402B8550(Owner* owner);   // 0x00000001402B8550
void sub_00000001402A1090(PresetUnit* pPresetUnit);   // 0x00000001402A1090
struct Object;
void sub_00000001402B3A30(Object*);   // 0x00000001402B3A30
void sub_000000014029E790(Object*);   // 0x000000014029E790

inline void EVENTS_RemoveRoom(Room* pRoom)
{
    char* pRegistry = (char*)sub_0000000140244490();
    Room* pRegistered = pRoom;
    sub_00000001402A3E80(pRegistry + 0xC8, (D2DrlgRoomStrc**)&pRegistered);
}
inline void DRLGOUTROOM_Free(Room* pRoom)
{
    EVENTS_RemoveRoom(pRoom);
    RoomData* pData = pRoom->pData;
    if (pData)
    {
        sub_00000001402B8550((Owner*)pData);
        GetAllocator()->Free(pData);
        pRoom->pData = nullptr;
    }
}
inline void DRLGPRESET_Free(Room* pRoom)
{
    EVENTS_RemoveRoom(pRoom);
    RoomData* pData = pRoom->pData;
    if (pData)
    {
        sub_00000001402A1AE0(pRoom);
        if (pData->pCells)
        {
            Allocator* pAllocator = GetAllocator();
            if (pData->pCells)
                pAllocator->Free(pData->pCells);
        }
        GetAllocator()->Free(pData);
        pRoom->pData = nullptr;
    }
}
__forceinline void DRLGROOM_RemoveOrth(Orth** ppOrths, Room* pRoom)
{
    Orth* pPrevious = *ppOrths;
    Orth* pOrth = pPrevious->pNext;
    if (pPrevious->nKind == 1 && pPrevious->pRoom == pRoom)
    {
        *ppOrths = pOrth;
        pOrth = pPrevious;
    }
    else
    {
        for (;;)
        {
            if (!pOrth)
                return;
            if (pOrth->nKind == 1 && pOrth->pRoom == pRoom)
                break;
            pPrevious = pOrth;
            pOrth = pOrth->pNext;
        }
        pPrevious->pNext = pOrth->pNext;
    }
    FreePool(pOrth);
}

// Frees a room: its warps, what its kind keeps, its preset units, its links with the rooms beside it, and its place in the level.
// 0x0000000140280610
void sub_0000000140280610(Room* pRoom)
{
    for (Warp* p = pRoom->warps; p;)
    {
        Warp* pWarp = p;
        p = p->pNext;
        GetAllocator()->Free(pWarp);
    }
    pRoom->warps = nullptr;
    pRoom->tNear.clear();
    switch (pRoom->nKind)
    {
    case 1:
        DRLGOUTROOM_Free(pRoom);
        break;
    case 2:
        DRLGPRESET_Free(pRoom);
        break;
    }
    for (PresetUnit* p = pRoom->pPresetUnits; p;)
    {
        PresetUnit* pUnit = p;
        p = p->pNext;
        sub_00000001402A1090(pUnit);
    }
    for (Orth* p = pRoom->orth; p;)
    {
        Orth* pOrth = p;
        p = p->pNext;
        if (pOrth->nKind == 1)
        {
            Room* pOther = pOrth->pRoom;
            DRLGROOM_RemoveOrth(&pRoom->orth, pOther);
            DRLGROOM_RemoveOrth(&pOther->orth, pRoom);
        }
    }
    for (Orth* p = pRoom->orth; p;)
    {
        Orth* pOrth = p;
        p = p->pNext;
        GetAllocator()->Free(pOrth);
    }
    Level* pLevel = pRoom->level;
    if (pLevel->pFirstRoom == pRoom)
    {
        pLevel->pFirstRoom = pRoom->next;
        --pLevel->nRooms;
    }
    else
    {
        for (Room** pp = &pLevel->pFirstRoom->next; *pp; pp = &(*pp)->next)
        {
            if (*pp == pRoom)
            {
                *pp = pRoom->next;
                --pLevel->nRooms;
                break;
            }
        }
    }
    sub_00000001402B3A30((Object*)pRoom);
    sub_000000014029E790((Object*)pRoom);
    Allocator* pAllocator = GetAllocator();
    pRoom->~Room();
    pAllocator->Free(pRoom);
}
