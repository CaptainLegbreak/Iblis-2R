struct Unit;
struct Record_14006CE00;
void sub_00000001400E2380(void*,int,int,int,int,int,int);                 // 0x00000001400E2380
Record_14006CE00* sub_000000014006CE00(unsigned char nVersion, int nId); // 0x000000014006CE00
void sub_000000014010F530(int,void*,void*,void*,bool);                   // 0x000000014010F530

// 0x0000000140076C00
void sub_0000000140076C00(Unit* pUnit, int nIndex)
{
    if (!pUnit)
        return;
    int nId = 0;
    sub_00000001400E2380(pUnit, nIndex, 2, 0, 0, 0, 0);
    switch (nIndex)
    {
    case 0x97:
        nId = 0x18C;
        break;
    case 0x98:
        nId = 0x18D;
        break;
    case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E:
        nId = 0x965;
        break;
    default:
    {
        Record_14006CE00* pRec = sub_000000014006CE00(*((unsigned char*)pUnit + 0x1BD), nIndex);
        if (pRec)
        {
            short n = *(short*)((char*)pRec + 0xDC);
            if (n >= 0)
                nId = n;
        }
        break;
    }
    }
    if (nId)
        sub_000000014010F530(nId, pUnit, 0, 0, false);
}
