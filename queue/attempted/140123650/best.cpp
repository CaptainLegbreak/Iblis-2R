// Looks up the unit's record (type and id, or type 0 and id -1 with no unit) and, when its count at 0x58 is
// positive, applies it to the target (0x1400E2380). Always returns 1.

struct sub_0000000140127A60_Entry
{
    char _00[0x58];
    short n58;
};
sub_0000000140127A60_Entry* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// iblis: differs the first argument is the unit's type byte, passed in cl

void sub_00000001400E2380(void* pTarget, int nCount, int nMode, int nArg3, int nArg4, int nArg5, int nArg6);   // 0x00000001400E2380

struct Unit_0000000140123650
{
    int nUnk00;
    int nId;                    // 0x04
    char pad08[0x1B5];
    unsigned char nType;        // 0x1BD
};

// 0x0000000140123650
int sub_0000000140123650(Unit_0000000140123650* pUnit, void* pTarget)
{
    if (pTarget)
    {
        unsigned char nType;
        int nId;
        if (pUnit)
        {
            nType = pUnit->nType;
            nId = pUnit->nId;
        }
        else
        {
            nType = 0;
            nId = -1;
        }
        sub_0000000140127A60_Entry* pEntry = sub_00000001400DD730(nType, nId);
        if (pEntry && pEntry->n58 > 0)
            sub_00000001400E2380(pTarget, pEntry->n58, 2, 0, 0, 0, 0);
    }
    return 1;
}
