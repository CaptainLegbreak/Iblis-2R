struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_000000014170AFF8[];   // 0x000000014170AFF8

struct Exception_1412A5770
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    Exception_1412A5770(const char* szWhat, int)
        : pVtbl(g_0000000141557A80), _Data()
    {
        __std_exception_data tInit = { szWhat, true };
        __std_exception_copy(&tInit, &_Data);
    }
};

struct BadConversion_1412A5770 : Exception_1412A5770
{
    BadConversion_1412A5770();
};

// 0x00000001412A5770
BadConversion_1412A5770::BadConversion_1412A5770()
    : Exception_1412A5770("bad conversion", 1)
{
    pVtbl = g_000000014170AFF8;
}
