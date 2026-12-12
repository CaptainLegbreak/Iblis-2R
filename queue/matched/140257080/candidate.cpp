// std::_Func_impl_no_alloc::_Do_call of a plain function pointer: unpacks the arguments passed by reference.
typedef void (*Callback)(unsigned char a1, void* a2, int a3, void* a4);

struct FuncImpl
{
    const void* pVtable;                    // 0x00
    Callback pfnCallback;                   // 0x08
};

// 0x0000000140257080
void sub_0000000140257080(FuncImpl* pThis, unsigned char* a1, void** a2, int* a3, void** a4)
{
    pThis->pfnCallback(*a1, *a2, *a3, *a4);
}
