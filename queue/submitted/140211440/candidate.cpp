// iblis: std:c++17
// Frees a level's build data: tells the listeners, keeps (or drops) each room's flag in a saved array, frees the rooms,
// the level's room data nodes, its maze, preset or outdoor info by type, and clears the rest; bKeep keeps what a
// rebuild needs.
#include <string.h>
#include <new>

struct Storage_14006E5A0
{
    unsigned long long aWords[5];

    Storage_14006E5A0(Storage_14006E5A0& other);
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

inline Storage_14006E5A0::Storage_14006E5A0(Storage_14006E5A0& other)
{
    aWords[0] = 1;
    sub_000000014006E5A0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

class Handler_14006E4A0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};
struct Listener_14006E4A0
{
    Storage_14006E5A0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_14006E4A0(Listener_14006E4A0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }
    ~Listener_14006E4A0()
    {
        Handler_14006E4A0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tHandler);
        }
    }
    Handler_14006E4A0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
    }
    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};
struct ListenerList_14006E4A0
{
    Listener_14006E4A0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};
struct Registry_140244490
{
    bool bEnabled;                          // 0x00
    char unk0x01[0x27];
    ListenerList_14006E4A0 tLevelFreed;     // 0x28
};
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator
{
    virtual void S0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void S2();
    virtual void S3();
    virtual void Free(void*);
};
__forceinline Allocator* GetAllocator()
{
    return reinterpret_cast<Allocator*>((char*)&allocator);
}
__forceinline void D2_FREE(void* pMemory)
{
    sub_000000014075F1C0();
    GetAllocator()->Free(pMemory);
}
__forceinline void D2_DELETE(void* const& pMemory)
{
    sub_000000014075F1C0();
    if (pMemory)
        GetAllocator()->Free(pMemory);
}

struct Grid
{
    char prefix[0x18];
    unsigned long long* cells;
    int* rows;

    void Clear()
    {
        if (rows)
        {
            sub_000000014075F1C0();
            if (rows)
                GetAllocator()->Free(rows);
        }
        cells = nullptr;
        rows = nullptr;
    }
};
struct Room;
void sub_0000000140280610(Room*); // 0x140280610
struct Tail;
void sub_00000001402B9580(Tail*); // 0x00000001402B9580
// iblis: differs the same record under this unit's own type name
struct Owner_1402A0FC0;
void sub_00000001402A0FC0(Owner_1402A0FC0* owner);   // 0x00000001402A0FC0
struct PresetUnit
{
    char unk0x00[0x10];
    PresetUnit* pNext;                      // 0x10
};
void sub_00000001402A1090(PresetUnit* unit);   // 0x00000001402A1090

struct RoomEx_140211440
{
    char unk0x00[0x48];
    RoomEx_140211440* pNext;                // 0x48
    char unk0x50[0xA0 - 0x50];
    unsigned int dwFlags;                   // 0xA0
};
struct RoomData_140211440
{
    char unk0x00[0x10];
    char tOwner[0x18];                      // 0x10
    char tTail[0x8];                        // 0x28
    Grid tGrid;                             // 0x30
    PresetUnit* pPresetUnits;               // 0x58
    char unk0x60[0x68 - 0x60];
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    RoomData_140211440* pNext;              // 0x88
};
struct LinkNode_140211440
{
    char unk0x00[0x10];
    LinkNode_140211440* pNext;              // 0x10
};
#pragma pack(push, 4)
struct Tail_140211440
{
    unsigned long long aZero[8];            // 0x00
    unsigned long long n40;                 // 0x40
    int n48;                                // 0x48
};
#pragma pack(pop)
struct D2DrlgLevelStrc
{
    int nDrlgType;                          // 0x000
    char unk0x004[4];
    int nRooms;                             // 0x008
    char unk0x00C[4];
    RoomEx_140211440* pFirstRoomEx;         // 0x010
    void** pMaze;                           // 0x018
    char unk0x020[0x34 - 0x20];
    char aData[0x180];                      // 0x034
    char unk0x1B4[0x1C0 - 0x1B4];
    RoomData_140211440* pRoomData;          // 0x1C0
    char unk0x1C8[0x1D8 - 0x1C8];
    void* p1D8;                             // 0x1D8
    char unk0x1E0[0x1F0 - 0x1E0];
    LinkNode_140211440* pLinks;             // 0x1F0
    char unk0x1F8[0x200 - 0x1F8];
    int n200;                               // 0x200
    char unk0x204[4];
    Tail_140211440 tTail;                   // 0x208
    char unk0x254[0x258 - 0x254];
    int* pRoomFlags;                        // 0x258
};
void DRLGOUTDOORS_FreeOutdoorInfo(D2DrlgLevelStrc* pLevel, int bKeepRoomData);   // 0x00000001402AD610

template<class T>
struct ParamHold
{
    T v;
    ParamHold(T p) : v(p) {}
};

// 0x0000000140211440
void sub_0000000140211440(void* pContext, D2DrlgLevelStrc* pLevel, int bKeep)
{
    ParamHold<int> tKeep(bKeep);
    D2DrlgLevelStrc* tEvent = pLevel;
    Registry_140244490* pRegistry = sub_0000000140244490();
    if (sub_0000000140244490()->bEnabled)
    {
        ListenerList_14006E4A0* pList = &pRegistry->tLevelFreed;
        for (Listener_14006E4A0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
        {
            Listener_14006E4A0 tListener(*pListener);
            tListener(&tEvent);
        }
    }

    if (tKeep.v)
    {
        if (!pLevel->pRoomFlags)
        {
            if (pLevel->nRooms)
            {
                sub_000000014075F1C0();
                const int nRooms = pLevel->nRooms;
                void* pMemory = GetAllocator()->Alloc(nRooms * sizeof(int), 4);
                pLevel->pRoomFlags = ::new (pMemory) int[nRooms]();
            }
            else
            {
                pLevel->nRooms = 0;
            }
        }
    }
    else if (pLevel->pRoomFlags)
    {
        D2_DELETE(reinterpret_cast<void* const&>(pLevel->pRoomFlags));
        pLevel->pRoomFlags = nullptr;
    }

    if (RoomEx_140211440* pRoom = pLevel->pFirstRoomEx)
    {
        long long i = 0;
        do
        {
            RoomEx_140211440* pCurrent = pRoom;
            pRoom = pRoom->pNext;
            if (pLevel->pRoomFlags)
                pLevel->pRoomFlags[i++] = pCurrent->dwFlags & 1;
            sub_0000000140280610(reinterpret_cast<Room*>(pCurrent));
        } while (pRoom);
        pLevel->pFirstRoomEx = nullptr;
        pLevel->nRooms = 0;
    }

    if (RoomData_140211440* pData = pLevel->pRoomData)
    {
        do
        {
            RoomData_140211440* pNext = pData->pNext;
            pData->tGrid.Clear();
            sub_00000001402B9580(reinterpret_cast<Tail*>(pData->tTail));
            sub_00000001402A0FC0(reinterpret_cast<Owner_1402A0FC0*>(pData->tOwner));
            for (PresetUnit* pUnit = pData->pPresetUnits; pUnit;)
            {
                PresetUnit* pCurrent = pUnit;
                pUnit = pUnit->pNext;
                sub_00000001402A1090(pCurrent);
            }
            if (pData->p68)
                D2_DELETE(pData->p68);
            if (pData->p70)
                D2_DELETE(pData->p70);
            if (pData->p78)
                D2_DELETE(pData->p78);
            if (pData->p80)
                D2_DELETE(pData->p80);
            D2_FREE(pData);
            pData = pNext;
        } while (pData);
        pLevel->pRoomData = nullptr;
    }

    switch (pLevel->nDrlgType)
    {
    case 1:
        if (!tKeep.v)
            pLevel->pMaze = nullptr;
        break;
    case 2:
        *pLevel->pMaze = nullptr;
        if (!tKeep.v)
        {
            D2_DELETE(reinterpret_cast<void* const&>(pLevel->pMaze));
            pLevel->pMaze = nullptr;
        }
        break;
    case 3:
        DRLGOUTDOORS_FreeOutdoorInfo(pLevel, tKeep.v);
        break;
    }

    memset(pLevel->aData, 0, sizeof(pLevel->aData));
    pLevel->n200 = 0;
    memset(&pLevel->tTail, 0, sizeof(pLevel->tTail));
    if (!tKeep.v && pLevel->p1D8)
    {
        D2_DELETE(pLevel->p1D8);
        pLevel->p1D8 = nullptr;
    }
    if (LinkNode_140211440* pLink = pLevel->pLinks)
    {
        do
        {
            LinkNode_140211440* pCurrent = pLink;
            pLink = pLink->pNext;
            D2_FREE(pCurrent);
        } while (pLink);
        pLevel->pLinks = nullptr;
    }
}
