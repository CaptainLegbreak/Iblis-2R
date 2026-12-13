typedef char* va_list_140B7E370;
extern "C" void __cdecl __va_start(va_list_140B7E370*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B7BD50(void* pObject, int nValue, va_list_140B7E370 args);   // 0x0000000140B7BD50

// 0x0000000140B7E370
int sub_0000000140B7E370(void* pObject, int nValue, ...)
{
    if (!pObject)
    {
        return 43;
    }

    va_list_140B7E370 args;
    __va_start(&args, nValue);
    return sub_0000000140B7BD50(pObject, nValue, args);
}
