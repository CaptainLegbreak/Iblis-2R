struct Obj_140FAEB00 { char pad[0x14c]; int n14C; char pad2[0x18c - 0x150]; bool b18C; };

// 0x0000000140FAEB00
int sub_0000000140FAEB00(Obj_140FAEB00* p)
{
    if (p->n14C != 0 || p->b18C)
        return 1;
    return 0;
}
