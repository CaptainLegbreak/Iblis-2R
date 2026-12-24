struct Obj_140ED5060 { char pad[0x58]; int nClass; char pad2[0x100 - 0x5c]; int nMode; char pad3[2]; bool bFlag; };

// 0x0000000140ED5060
int sub_0000000140ED5060(const Obj_140ED5060* p)
{
    if (p->nMode == 2 && p->nClass == 0x21)
        return p->bFlag == 0;
    return 2;
}
