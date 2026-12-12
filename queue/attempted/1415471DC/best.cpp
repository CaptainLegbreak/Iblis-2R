struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5B10[];   // 0x00000001415E5B10

struct sub_00000001415471DC_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_00000001415471DC_Exception(const sub_00000001415471DC_Exception& other);
};

// 0x00000001415471DC
sub_00000001415471DC_Exception::sub_00000001415471DC_Exception(const sub_00000001415471DC_Exception& other)
    : pVtbl(g_00000001415E5A80), _Data()
{
    __std_exception_copy(&other._Data, &_Data);
    pVtbl = g_00000001415E5B10;
}
