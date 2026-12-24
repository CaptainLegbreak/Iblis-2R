typedef char* va_list_140B04400;
extern "C" void __cdecl __va_start(va_list_140B04400*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140B01DE0(void* pObject, int nValue, va_list_140B04400 args);   // 0x0000000140B01DE0

// 0x0000000140B04400
int sub_0000000140B04400(void* pObject, int nValue, ...)
{
    if (!pObject)
    {
        return 43;
    }

    va_list_140B04400 args;
    __va_start(&args, nValue);
    return sub_0000000140B01DE0(pObject, nValue, args);
}
