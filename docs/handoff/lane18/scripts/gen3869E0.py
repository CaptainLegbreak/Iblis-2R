s=open('queue/matched/140386AD0/candidate.cpp').read()
s=s.replace('''struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};''','''struct D2ActiveRoomStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x28 - 0x04];
    D2ActiveRoomStrc* pRoom;                // 0x28
    char unk0x30[0x310 - 0x30];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    QuestList* quests;                      // 0x21D8
};''')
s=s.replace('''struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};''','''struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomsNear;         // 0x00
    char unk0x08[0x18 - 0x08];
    RoomData* data;                         // 0x18
    char unk0x20[0x40 - 0x20];
    int nNumRoomsNear;                      // 0x40
};''')
s=s.replace('unsigned char sub_00000001402593D0(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0\n','')
a=s.index('// Quest 35:')
s=s[:a]+open('/home/claude/exp/3869E0_body.cpp').read()
open('work/1403869E0/candidate.cpp','w').write(s)
