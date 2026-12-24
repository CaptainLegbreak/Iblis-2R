struct Obj_140BB7CA0 { char pad[0x10]; long long nTimeout; };
void sub_0000000140BB8020(Obj_140BB7CA0* pThis);   // 0x0000000140BB8020

// 0x0000000140BB7CA0
void sub_0000000140BB7CA0(Obj_140BB7CA0* pThis)
{
    pThis->nTimeout = 40000000000LL;
    sub_0000000140BB8020(pThis);
}
