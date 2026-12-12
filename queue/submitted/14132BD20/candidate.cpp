struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001417F85F0[];   // 0x00000001417F85F0

struct Exception_14132BD20
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    Exception_14132BD20(const char* szWhat, int)
        : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_data tInit = { szWhat, true };
        __std_exception_copy(&tInit, &_Data);
    }
};

struct BadConversion_14132BD20 : Exception_14132BD20
{
    BadConversion_14132BD20();
};

// 0x000000014132BD20
BadConversion_14132BD20::BadConversion_14132BD20()
    : Exception_14132BD20("bad conversion", 1)
{
    pVtbl = g_00000001417F85F0;
}
