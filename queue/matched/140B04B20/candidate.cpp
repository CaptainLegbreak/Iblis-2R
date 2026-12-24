typedef void (*FreeFunc)();
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// 0x0000000140B04B20
void sub_0000000140B04B20(char* pThis)
{
    ((void (*)(void*))gpfn_00000001418A86E8)(*(void**)(pThis + 0x20));
    *(void**)(pThis + 0x20) = 0;
}
