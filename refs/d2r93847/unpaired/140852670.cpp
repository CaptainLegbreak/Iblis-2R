extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

struct sub_0000000140852670_Closure
{
    void** ppValue;
};

bool sub_0000000140851BE0(sub_0000000140852670_Closure* pClosure);   // 0x0000000140851BE0

// 0x0000000140852670
int sub_0000000140852670(void* pUnused, void* pValue)
{
    sub_0000000140852670_Closure tClosure;
    tClosure.ppValue = &pValue;
    if (sub_0000000140851BE0(&tClosure))
    {
        __debugbreak();
    }

    return 0;
}
