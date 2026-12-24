struct Obj_140F2A7D0 { char pad[0x14c]; int n14C; char pad2[0x18c - 0x150]; bool b18C; };

// 0x0000000140F2A7D0
int sub_0000000140F2A7D0(Obj_140F2A7D0* p)
{
    if (p->n14C != 0 || p->b18C)
        return 1;
    return 0;
}
