struct Args_14061D950 { void* a; char pad08[8]; void* b; char pad18[8]; void* c; char pad28[8]; void* d; char pad38[8]; void* e; };
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);

// 0x000000014061D950
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback)
{
    pfnCallback(pArgs->a, pArgs->b, pArgs->c, pArgs->d, pArgs->e);
}
