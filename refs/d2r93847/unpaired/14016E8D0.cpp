// 0x000000014016E8D0  D2Client\src\Quest\QuestsFX.cpp
// D2R-only: in level 8 (the Den of Evil), while the flag at 0x142A8D0B4 is set, runs the room's effect
// (0x140170590). Written from the disassembly.

struct D2ActiveRoomStrc;

extern int g_0000000142A8D0B4;   // 0x0000000142A8D0B4

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_0000000140170590(D2ActiveRoomStrc* pRoom);   // 0x0000000140170590

// 0x000000014016E8D0
void sub_000000014016E8D0(D2ActiveRoomStrc* pRoom)
{
    if (DUNGEON_GetLevelIdFromRoom(pRoom) == 8 && g_0000000142A8D0B4)
        sub_0000000140170590(pRoom);
}
