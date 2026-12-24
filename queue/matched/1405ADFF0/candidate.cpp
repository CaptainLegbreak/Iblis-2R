struct Args_1405ADFF0 { void* a; char pad08[8]; void* b; char pad18[8]; void* c; char pad28[8]; void* d; char pad38[8]; void* e; };
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);

// 0x00000001405ADFF0
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback)
{
    pfnCallback(pArgs->a, pArgs->b, pArgs->c, pArgs->d, pArgs->e);
}
