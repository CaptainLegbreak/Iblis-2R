struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern const void* const g_0000000141558BB8[];   // 0x0000000141558BB8

struct sub_00000001414A1DA0_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_00000001414A1DA0_Exception(const sub_00000001414A1DA0_Exception& other);
};

// 0x00000001414A1DA0
sub_00000001414A1DA0_Exception::sub_00000001414A1DA0_Exception(const sub_00000001414A1DA0_Exception& other)
    : pVtbl(g_0000000141557A80), _Data()
{
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = (void**)g_0000000141558BB8;
}
