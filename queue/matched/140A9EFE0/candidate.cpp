// 0x0000000140A9EFE0  std::exception's copy constructor

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_0000000141557A80[];   // 0x0000000141557A80

struct sub_0000000140A9EFE0_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_0000000140A9EFE0_Exception(const sub_0000000140A9EFE0_Exception& other);
};

// 0x0000000140A9EFE0
sub_0000000140A9EFE0_Exception::sub_0000000140A9EFE0_Exception(const sub_0000000140A9EFE0_Exception& other)
    : pVtbl(g_0000000141557A80), _Data()
{
    __std_exception_copy(&other._Data, &_Data);
}
