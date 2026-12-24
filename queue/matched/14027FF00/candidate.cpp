struct D2DrlgRoomStrc;
struct Level_14027FBA0;

struct D2DrlgLevelStrc
{
    char unk0x000[0x1C8];
    Level_14027FBA0* pLevel1C8;             // 0x1C8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x38];
    D2DrlgRoomStrc* pPrev;                  // 0x38
    char unk0x40[0x70 - 0x40];
    unsigned char nType;                    // 0x70
    char unk0x71[0x90 - 0x71];
    D2DrlgLevelStrc* pLevel;                // 0x90
    char unk0x98[0x1B0 - 0x98];
    D2DrlgRoomStrc* pNext;                  // 0x1B0
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x000000014027FAF0
__declspec(noinline) void sub_000000014027FAF0(void* pValue, unsigned char nType)
// iblis: differs the type is read as a byte (movzx dl), where the declarations pass an int
{
    D2DrlgRoomStrc* pRoom = (D2DrlgRoomStrc*)pValue;
    if (pRoom->nType == nType)
        return;

    if (pRoom->pNext && pRoom->pPrev)
    {
        pRoom->pNext->pPrev = pRoom->pPrev;
        pRoom->pPrev->pNext = pRoom->pNext;
        pRoom->pNext = 0;
        pRoom->pPrev = 0;
    }

    if (nType < 4)
    {
        D2DrlgRoomStrc* pHead = (D2DrlgRoomStrc*)((char*)pRoom->pLevel->pLevel1C8 + ((unsigned long long)nType * 0x1C0 + 0x130));
        pRoom->pPrev = pHead;
        pRoom->pNext = pHead->pNext;
        pHead->pNext->pPrev = pRoom;
        pHead->pNext = pRoom;
        pRoom->nType = nType;
    }
}
}

struct Slots_14027FF00
{
    char pad0[0x28];
    unsigned short aSlots[4];               // 0x28
    char pad30[0x70 - 0x30];
    unsigned char nActive;                  // 0x70
};

// Keeps the active slot when it is filled; otherwise moves to the first filled slot (4 when none is).
// 0x000000014027FF00
void sub_000000014027FF00(void* pContext, Slots_14027FF00* pSlots)
{
    unsigned char nActive = pSlots->nActive;
    if (nActive < 4 && pSlots->aSlots[nActive])
        return;
    unsigned char nIndex = 0;
    for (; nIndex < 4; ++nIndex)
    {
        if (pSlots->aSlots[nIndex])
            break;
    }
    sub_000000014027FAF0(pSlots, nIndex);
    pSlots->nActive = nIndex;
}
