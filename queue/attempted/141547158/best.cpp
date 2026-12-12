struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E5AF8[];   // 0x00000001415E5AF8

struct Exception_141547158
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    Exception_141547158(const Exception_141547158& other)
        : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Middle_141547158 : Exception_141547158
{
    Middle_141547158(const Middle_141547158& other) : Exception_141547158(other) {}
};

struct sub_0000000141547158_Exception : Middle_141547158
{
    sub_0000000141547158_Exception(const sub_0000000141547158_Exception& other);
};

// 0x0000000141547158
sub_0000000141547158_Exception::sub_0000000141547158_Exception(const sub_0000000141547158_Exception& other)
        : Middle_141547158(other)
{
    pVtbl = g_00000001415E5AF8;
}
