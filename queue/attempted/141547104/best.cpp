struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5AB0[];   // 0x00000001415E5AB0

struct sub_0000000141547104_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_0000000141547104_Exception(const sub_0000000141547104_Exception& other);
};

// 0x0000000141547104
sub_0000000141547104_Exception::sub_0000000141547104_Exception(const sub_0000000141547104_Exception& other)
    : pVtbl(g_00000001415E5A80), _Data()
{
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = g_00000001415E5AB0;
}
