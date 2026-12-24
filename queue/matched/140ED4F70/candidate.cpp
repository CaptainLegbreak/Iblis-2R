struct Obj_140ED4F70 { char pad[0x58]; int nClass; char pad2[0x100 - 0x5c]; int nMode; char pad3; bool bFlag; };

// 0x0000000140ED4F70
int sub_0000000140ED4F70(const Obj_140ED4F70* p)
{
    if (p->nMode == 2 && p->nClass == 0x1b)
        return p->bFlag == 0;
    return 2;
}
