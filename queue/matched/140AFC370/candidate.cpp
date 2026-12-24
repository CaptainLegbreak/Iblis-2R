typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);

void sub_0000000140B12BB0(void* pObject, int nValue, void* pArg);   // 0x0000000140B12BB0

// 0x0000000140AFC370
void sub_0000000140AFC370(void* pObject, int nValue, ...)
{
    va_list args;
    __va_start(&args, nValue);
    void* pArg = *(void**)((args += sizeof(void*)) - sizeof(void*));
    sub_0000000140B12BB0(pObject, nValue, pArg);
}
