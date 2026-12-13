struct Entry_140126B60
{
    char aUnk00[0x4E];
    short nY;      // 0x4E
    short nZ;      // 0x50
    char aUnk52[0x3E];
    int nA;        // 0x90
    int nB;        // 0x94
};

struct Unit_140126B60
{
    char aUnk000[0x4];
    int nId;                 // 0x004
    char aUnk008[0x1B5];
    unsigned char nType;     // 0x1BD
};

Entry_140126B60* sub_00000001400DD730(int nType, int nId);   // 0x00000001400DD730
// iblis: differs this caller passes the unit's type byte, not a context pointer
void sub_00000001401267F0(Unit_140126B60* pUnit, int nA, int nB, int nY, int nZ);   // 0x00000001401267F0

// 0x0000000140126B60
int sub_0000000140126B60(Unit_140126B60* pUnit)
{
    Entry_140126B60* pEntry = sub_00000001400DD730(pUnit ? pUnit->nType : 0, pUnit ? pUnit->nId : -1);
    if (pEntry)
        sub_00000001401267F0(pUnit, pEntry->nA, pEntry->nB, pEntry->nY, pEntry->nZ);
    return 1;
}
