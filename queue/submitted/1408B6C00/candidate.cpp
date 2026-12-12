// Calls the callback in argument 3 with the pointer argument 1 points to.
// 0x00000001408B6C00
void sub_00000001408B6C00(void** ppValue, void* pUnused, void (*pfnCallback)(void*))
{
    pfnCallback(*ppValue);
}
