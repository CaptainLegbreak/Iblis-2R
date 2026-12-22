struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern const void* const g_00000001415E5B10;   // 0x00000001415E5B10

struct Exception_1415471DC
{
    const void* pVtbl;                  // 0x00
    __std_exception_data _Data;         // 0x08

    Exception_1415471DC(const Exception_1415471DC& other);
};

// 0x00000001415471DC
Exception_1415471DC::Exception_1415471DC(const Exception_1415471DC& other)
{
    __std_exception_data tZero = {};
    pVtbl = g_00000001415E5A80;
    _ReadWriteBarrier();
    _Data = tZero;
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = &g_00000001415E5B10;
}
