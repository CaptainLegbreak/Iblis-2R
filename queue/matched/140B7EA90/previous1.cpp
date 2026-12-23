typedef void (*D2Callback140B76800)();
extern D2Callback140B76800 gpfn_0000000141997548;   // 0x0000000141997548

// 0x0000000140B7EA90
void sub_0000000140B7EA90(char* pThis)
{
    ((void (*)(void*))gpfn_0000000141997548)(*(void**)(pThis + 0x20));
    *(void**)(pThis + 0x20) = 0;
}
