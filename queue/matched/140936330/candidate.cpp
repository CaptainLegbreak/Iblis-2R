struct Obj_140936330 { char pad[0x344]; int nMode; };
void sub_0000000140940760(Obj_140936330* pThis);   // 0x0000000140940760
void sub_0000000140940960(Obj_140936330* pThis);   // 0x0000000140940960

// 0x0000000140936330
void sub_0000000140936330(Obj_140936330* pThis)
{
    if (!pThis->nMode)
        sub_0000000140940760(pThis);
    else
        sub_0000000140940960(pThis);
}
