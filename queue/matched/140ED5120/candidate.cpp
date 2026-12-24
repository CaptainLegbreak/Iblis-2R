struct Obj_140ED5120 { char pad[0x58]; int nClass; char pad2[0x100 - 0x5c]; int nMode; char pad3[2]; bool bFlag; };

// 0x0000000140ED5120
int sub_0000000140ED5120(const Obj_140ED5120* p)
{
    if (p->nMode == 1 && p->nClass == 0x1b)
        return p->bFlag == 0;
    return 2;
}
