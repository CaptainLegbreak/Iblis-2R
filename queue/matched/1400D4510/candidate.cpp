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

struct Entry_1400D4A90;

struct Owner_1400D4510
{
    char pad000[0xB40];
    int* pGroups;                       // 0xB40
    unsigned long long nGroups;         // 0xB48
};

Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
float sub_00000001400D4B00(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, int nId);   // 0x00000001400D4B00

// The value of the last of the owner's groups that is the skill's, or -1.
// 0x00000001400D4510
float sub_00000001400D4510(Owner_1400D4510* pOwner, Unit* pUnit, void* pTarget, int nSkill)
{
    float fResult = -1.0f;
    int nGroup = sub_0000000140067390(!pUnit ? 0 : pUnit->tableIndex, nSkill)->nGroup;
    for (int* p = pOwner->pGroups; p != pOwner->pGroups + pOwner->nGroups; ++p)
    {
        int nId = *p;
        if (nGroup == nId)
        {
            fResult = sub_00000001400D4B00(pOwner, reinterpret_cast<Entry_1400D4A90*>(pUnit), pTarget, nId);
            if (fResult != -1.0f)
                return fResult;
        }
    }
    return fResult;
}
