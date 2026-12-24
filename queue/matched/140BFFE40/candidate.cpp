struct Obj_140BFFE40 { char pad[8]; int nState; };

void sub_0000000140BFFE60(Obj_140BFFE40* p); // 0x0000000140BFFE60

// 0x0000000140BFFE40
void sub_0000000140BFFE40(Obj_140BFFE40* p)
{
    sub_0000000140BFFE60(p);
    p->nState = 2;
}
