// iblis: std:c++17
// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

typedef void (*Fn_140DA1980)(void*, void*);
struct Object_140DA1980;
struct Object_140DA1980_1;
struct Object_140DA1980_2;
struct ROOM;
struct UNIT;
struct Object_140DA1980_2
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
    char _unk0x107[0x20D1];
    Object_140DA1980** p21E0;               // 0x21D8
};
struct Object_140DA1980_1
{
    Object_140DA1980_2* p00;                // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0xC];
    UNIT* p18;                              // 0x18
};
struct Object_140DA1980
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x1];
    unsigned char n12;                      // 0x12
    char _unk0x13[0x25D];
    Fn_140DA1980 ap270[1];                  // 0x270
    char _unk0x278[0x98];
    Object_140DA1980* p310;                 // 0x310
};

int DUNGEON_GetLevelIdFromRoom(ROOM*);   // 0x000000014090C630
bool DrlgGetActNum(unsigned char, int);   // 0x00000001409A5C40
ROOM* UnitGetRoom(UNIT*);   // 0x00000001409F7870

// 0x0000000140DA1980
void sub_0000000140DA1980(Object_140DA1980_1* pArg1, unsigned char nArg2, unsigned char nArg3)
{
    Object_140DA1980** pLocal1 = pArg1->p00->p21E0;
    if (!pLocal1)
        return;
    Object_140DA1980* pLocal2 = *pLocal1;
    unsigned char nLocal3 = 255;
    if (nArg3 == 1)
    {
        ROOM* pLocal4 = UnitGetRoom(pArg1->p18);
        if (pLocal4)
        {
            int nLocal5 = DUNGEON_GetLevelIdFromRoom(pLocal4);
            unsigned char nLocal6 = pArg1->p00->n106;
            nLocal3 = DrlgGetActNum(nLocal6, nLocal5);
        }
    }
    while (pLocal2)
    {
        if (pLocal2->ap270[pArg1->n08] && (nArg2 || pLocal2->n12 == 1))
        {
            if (nLocal3 != 255 && nLocal3 != pLocal2->n10)
            {
                pLocal2 = pLocal2->p310;
                continue;
            }
            pLocal2->ap270[pArg1->n08](pLocal2, pArg1);
        }
        pLocal2 = pLocal2->p310;
    }
}
