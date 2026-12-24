// Passes its first 1 argument(s) to the callback in argument 2.
// 0x00000001414B9B0C
void sub_00000001414B9B0C(void* pArg0, void (*pfnCallback)(void*))
{
    pfnCallback(pArg0);
}
