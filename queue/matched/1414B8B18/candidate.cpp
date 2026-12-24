struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern const void* const g_0000000141557AF8;   // 0x0000000141557AF8

struct Exception_1414B8B18
{
    const void* pVtbl;                  // 0x00
    __std_exception_data _Data;         // 0x08

    Exception_1414B8B18(const Exception_1414B8B18& other);
};

// 0x00000001414B8B18
Exception_1414B8B18::Exception_1414B8B18(const Exception_1414B8B18& other)
{
    __std_exception_data tZero = {};
    pVtbl = g_0000000141557A80;
    _ReadWriteBarrier();
    _Data = tZero;
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = &g_0000000141557AF8;
}
