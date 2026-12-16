struct D2DrlgRoomStrc;
struct Level_1402C9080;

struct D2DrlgLevelStrc
{
    char unk0x000[0x1C8];
    Level_1402C9080* pLevel1C8;             // 0x1C8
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

// 0x00000001402C8FD0
void sub_00000001402C8FD0(void* pValue, unsigned char nType)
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
