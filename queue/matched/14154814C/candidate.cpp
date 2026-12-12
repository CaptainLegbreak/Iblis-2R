// Passes its first 1 argument(s) to the callback in argument 2.
// 0x000000014154814C
void sub_000000014154814C(void* pArg0, void (*pfnCallback)(void*))
{
    pfnCallback(pArg0);
}
