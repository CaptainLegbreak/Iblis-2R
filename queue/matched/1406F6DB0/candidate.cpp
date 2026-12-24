// Calls the callback in argument 2 with argument 3.
// 0x00000001406F6DB0
void sub_00000001406F6DB0(void* pUnused, void (*pfnCallback)(void*), void* pArg)
{
    pfnCallback(pArg);
}
