struct Obj_140C32C10 { char pad[0x10]; long long nTimeout; };
void sub_0000000140C32F90(Obj_140C32C10* pThis);   // 0x0000000140C32F90

// 0x0000000140C32C10
void sub_0000000140C32C10(Obj_140C32C10* pThis)
{
    pThis->nTimeout = 40000000000LL;
    sub_0000000140C32F90(pThis);
}
