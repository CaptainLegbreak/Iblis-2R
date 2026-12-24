// Calls the callback in argument 3 with the pointer argument 1 points to.
// 0x0000000140845780
void sub_0000000140845780(void** ppValue, void* pUnused, void (*pfnCallback)(void*))
{
    pfnCallback(*ppValue);
}
