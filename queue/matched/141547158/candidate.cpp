struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern const void* const g_00000001415E5AF8;   // 0x00000001415E5AF8

struct Exception_141547158
{
    const void* pVtbl;                  // 0x00
    __std_exception_data _Data;         // 0x08

    Exception_141547158(const Exception_141547158& other);
};

// 0x0000000141547158
Exception_141547158::Exception_141547158(const Exception_141547158& other)
{
    __std_exception_data tZero = {};
    pVtbl = g_00000001415E5A80;
    _ReadWriteBarrier();
    _Data = tZero;
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = &g_00000001415E5AF8;
}
