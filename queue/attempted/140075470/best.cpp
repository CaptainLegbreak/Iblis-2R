struct MonsterStats
{
    unsigned char reserved[4];
    unsigned char flagsLo;
    unsigned char flagsHi;
};

struct Unit_0000000140075470
{
    int type;                          // 0x000
    int classId;                       // 0x004
    unsigned char reserved[0x1BD - 8];
    unsigned char tableIndex;          // 0x1BD
};

int sub_0000000140294290(void* p, int n);   // 0x0000000140294290
MonsterStats* sub_000000014006CB50(unsigned char nTable, int nClassId);   // 0x000000014006CB50

// 0x0000000140075470
int sub_0000000140075470(void* pUnused, Unit_0000000140075470* pUnit)
{
    if (sub_0000000140294290(pUnit, 0) && pUnit && pUnit->type == 1)
    {
        MonsterStats* pStats = sub_000000014006CB50(pUnit->tableIndex, pUnit->classId);
        if (pStats && ((*(unsigned short*)&pStats->flagsLo) & 0x1000))
            return 1;
    }
    return 0;
}
