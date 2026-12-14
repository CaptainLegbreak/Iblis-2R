// Clears flag 0x10000 on the unit and sets flag 4 unless it is a monster whose stats lack bit 2 of byte 5;
// for a player, then runs feature 12 if the global switch is on and it is not active yet.

struct MonsterStats
{
    char _unk0x00[0x5];
    unsigned char flags;                             // +0x05
};

struct Unit
{
    int type;                                        // +0x00
    int classId;                                     // +0x04
    char _unk0x08[0x11C];
    unsigned int flags;                              // +0x124
    char _unk0x128[0x95];
    unsigned char tableIndex;                        // +0x1BD
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
void sub_00000001400A0E00(int, int); // 0x1400A0E00

// 0x0000000140076350
void sub_0000000140076350(Unit* pUnit)
{
    pUnit->flags &= ~0x10000u;
    if (pUnit->type == 1)
    {
        MonsterStats* pStats = sub_000000014006CB50(pUnit->tableIndex, pUnit->classId);
        if (pStats && (pStats->flags & 2))
            pUnit->flags |= 4;
    }
    else
    {
        pUnit->flags |= 4;
    }
    if (pUnit->type == 0 && g_0000000141EBE4B7 && !sub_00000001400A03E0(12))
        sub_00000001400A0E00(12, 0);
}
