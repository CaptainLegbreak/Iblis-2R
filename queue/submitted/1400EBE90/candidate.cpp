struct Unit
{
    char pad000[0x1BD];
    unsigned char tableIndex;           // 0x1BD
};

struct Record_1401B7560
{
    char pad00[0x2C];
    signed char nGroup;                 // 0x2C
};

struct Entry_1400EC250;

struct Owner_1400EBE90
{
    char pad000[0xB40];
    int* pGroups;                       // 0xB40
    unsigned long long nGroups;         // 0xB48
};

Record_1401B7560* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
float sub_00000001400EC2C0(void* pOwner, Entry_1400EC250* pEntry, void* pTarget, int nId);   // 0x00000001400EC2C0

// The value of the last of the owner's groups that is the skill's, or -1.
// 0x00000001400EBE90
float sub_00000001400EBE90(Owner_1400EBE90* pOwner, Unit* pUnit, void* pTarget, int nSkill)
{
    float fResult = -1.0f;
    int nGroup = sub_000000014006CD90(!pUnit ? 0 : pUnit->tableIndex, nSkill)->nGroup;
    for (int* p = pOwner->pGroups; p != pOwner->pGroups + pOwner->nGroups; ++p)
    {
        int nId = *p;
        if (nGroup == nId)
        {
            fResult = sub_00000001400EC2C0(pOwner, reinterpret_cast<Entry_1400EC250*>(pUnit), pTarget, nId);
            if (fResult != -1.0f)
                return fResult;
        }
    }
    return fResult;
}
