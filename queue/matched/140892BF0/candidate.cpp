// Copies one of the source's two nine-value groups (group 0 or 1, chosen by nIndex) into the target's fields at
// 0x2C to 0x38 and 0x40 to 0x50, then always copies the value at 0x48 into 0x3C.
struct Group_140892BF0
{
    int aValues[9];                         // 0x00
};

struct Source_140892BF0
{
    Group_140892BF0 aGroups[2];             // 0x00
    int nValue48;                           // 0x48
};

struct Target_140892BF0
{
    char aUnk00[0x2C];
    int nValue2C;                           // 0x2C
    int nValue30;                           // 0x30
    int nValue34;                           // 0x34
    int nValue38;                           // 0x38
    int nValue3C;                           // 0x3C
    int nValue40;                           // 0x40
    int nValue44;                           // 0x44
    int nValue48;                           // 0x48
    int nValue4C;                           // 0x4C
    int nValue50;                           // 0x50
};

inline void Assign_140892BF0(Target_140892BF0* pTarget, const Group_140892BF0& tGroup)
{
    pTarget->nValue2C = tGroup.aValues[0];
    pTarget->nValue30 = tGroup.aValues[1];
    pTarget->nValue34 = tGroup.aValues[2];
    pTarget->nValue38 = tGroup.aValues[3];
    pTarget->nValue40 = tGroup.aValues[4];
    pTarget->nValue44 = tGroup.aValues[5];
    pTarget->nValue48 = tGroup.aValues[6];
    pTarget->nValue4C = tGroup.aValues[7];
    pTarget->nValue50 = tGroup.aValues[8];
}

// 0x0000000140892BF0
void sub_0000000140892BF0(Target_140892BF0* pTarget, const Source_140892BF0* pSource, int nIndex)
{
    switch (nIndex)
    {
    case 0:
        Assign_140892BF0(pTarget, pSource->aGroups[0]);
        break;
    case 1:
        Assign_140892BF0(pTarget, pSource->aGroups[1]);
        break;
    }
    pTarget->nValue3C = pSource->nValue48;
}
