struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern const void* const g_00000001415E5B28;   // 0x00000001415E5B28

struct Exception_14154729C
{
    const void* pVtbl;                  // 0x00
    __std_exception_data _Data;         // 0x08

    Exception_14154729C(const Exception_14154729C& other);
};

// 0x000000014154729C
Exception_14154729C::Exception_14154729C(const Exception_14154729C& other)
{
    __std_exception_data tZero = {};
    pVtbl = g_00000001415E5A80;
    _ReadWriteBarrier();
    _Data = tZero;
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = &g_00000001415E5B28;
}
