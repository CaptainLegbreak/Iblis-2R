struct Args_140F42C10 { void* a; char pad08[8]; void* b; char pad18[8]; void* c; char pad28[8]; void* d; char pad38[8]; int e; char pad44[0xC]; int f; };
typedef void (*Callback_140F42C10)(void* a, void* b, void* c, void* d, int e, int f);

// 0x0000000140F42C10
void sub_0000000140F42C10(Args_140F42C10* pArgs, void* pUnused, Callback_140F42C10 pfnCallback)
{
    pfnCallback(pArgs->a, pArgs->b, pArgs->c, pArgs->d, pArgs->e, pArgs->f);
}
