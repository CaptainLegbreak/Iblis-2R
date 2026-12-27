// iblis: std:c++17
// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

typedef bool (*Fn_140DA04C0)(void*, void*, void*, void*, void*);
struct D2ClientStrc;
struct D2GameStrc;
struct D2QuestDataStrc;
struct Object_140DA04C0;
struct Object_140DA04C0_1;
struct Object_140DA04C0_2;
struct ROOM;
struct UNIT;
struct Object_140DA04C0_2
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};
struct Object_140DA04C0_1
{
    char _unk0x00;
};
struct Object_140DA04C0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    unsigned short n04;                     // 0x04
};
struct D2QuestDataStrc
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
    char _unk0x11[0xB];
    unsigned char nStatusFlags;             // 0x1C
    char _unk0x1D[0x2D3];
    int n2F0;                               // 0x2F0
    char _unk0x2F4[0x4];
    Fn_140DA04C0 p2F8;                      // 0x2F8
};
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x20D1];
    Object_140DA04C0_2* p21E0;              // 0x21D8
};

int DUNGEON_GetLevelIdFromRoom(ROOM*);   // 0x000000014090C630
bool DrlgGetActNum(unsigned char, int);   // 0x00000001409A5C40
ROOM* UnitGetRoom(UNIT*);   // 0x00000001409F7870
void* sub_0000000140BC9360(void*, void*);   // 0x0000000140BC9360
void sub_0000000140C78E20(void*, void*);   // 0x0000000140C78E20
D2ClientStrc* UnitGetClient(UNIT*);   // 0x0000000140C99910
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*, int);   // 0x0000000140D9F660
void sub_0000000140DA1D20(void*, void*, void*);   // 0x0000000140DA1D20
unsigned short sub_0000000140E0DA70(void*);   // 0x0000000140E0DA70
unsigned short sub_0000000140F136F0(void*);   // 0x0000000140F136F0

// 0x0000000140DA04C0
void sub_0000000140DA04C0(D2GameStrc* pArg1, UNIT* pArg2, unsigned char nArg3)
{
    D2QuestDataStrc* pLocal1 = QUESTS_GetQuestData(pArg1, nArg3);
    if (!pLocal1)
        return;
    D2ClientStrc* pLocal2 = UnitGetClient(pArg2);
    ROOM* pLocal3 = UnitGetRoom(pArg2);
    if (pLocal3)
    {
        int nLocal4 = DUNGEON_GetLevelIdFromRoom(pLocal3);
        if (nLocal4 != 0 && pLocal1->n10 == DrlgGetActNum(pArg1->nDataSet, nLocal4))
        {
            Object_140DA04C0 tLocal5 = {};
            tLocal5.n00 = 93;
            tLocal5.n02 = pLocal1->nStatusFlags;
            tLocal5.n01 = nArg3;
            Object_140DA04C0_1 tLocal6;
            tLocal5.n03 = 0;
            void* pLocal7 = sub_0000000140BC9360(pArg1, pArg2);
            if (!pLocal1->p2F8)
                sub_0000000140DA1D20(pLocal1, &tLocal5.n03, pLocal7);
            else
            {
                unsigned char nLocal8 = 0;
                if (pLocal1->p2F8(pLocal1, pArg2, pArg1->p21E0->p10, pLocal7, &nLocal8) == true)
                    tLocal5.n03 = nLocal8;
            }
            if (pLocal1->n2F0 == 1)
                tLocal5.n04 = sub_0000000140F136F0(pLocal1);
            else if (pLocal1->n2F0 == 36)
                tLocal5.n04 = sub_0000000140E0DA70(pLocal1);
            sub_0000000140C78E20(pLocal2, &tLocal5);
        }
    }
}
