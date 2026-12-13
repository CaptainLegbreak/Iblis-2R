struct Obj_140DD42B0 { char pad[0x4c]; int n4C; char pad2[0x1c0 - 0x50]; int nState; char pad3[0x248 - 0x1c4]; int n248; };

// 0x0000000140DD42B0
int sub_0000000140DD42B0(Obj_140DD42B0* p, int nValue)
{
    int nState = p->nState;
    if (nState != 0 && nState != 7)
        return 0x36;
    p->n248 = nValue;
    p->n4C = nValue;
    return 0;
}
