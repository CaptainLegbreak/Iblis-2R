struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern const void* const g_00000001415E6BB8[];   // 0x00000001415E6BB8

struct sub_00000001415303E0_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_00000001415303E0_Exception(const sub_00000001415303E0_Exception& other);
};

// 0x00000001415303E0
sub_00000001415303E0_Exception::sub_00000001415303E0_Exception(const sub_00000001415303E0_Exception& other)
    : pVtbl(g_00000001415E5A80), _Data()
{
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = (void**)g_00000001415E6BB8;
}
