// 0x000000014156FAB4  copy constructor of an exception derived from std::exception

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E8370[];   // 0x00000001415E8370

struct sub_0000000140B18D70_Exception
{
    void** pVtbl;                   // 0x00
    __std_exception_data _Data;     // 0x08

    sub_0000000140B18D70_Exception(const sub_0000000140B18D70_Exception& other)
        : pVtbl(g_00000001415E5A80), _Data()
    {
        __std_exception_copy(&other._Data, &_Data);
    }
};

struct Exception_14156FAB4 : sub_0000000140B18D70_Exception
{
    Exception_14156FAB4(const Exception_14156FAB4& other);
};

// 0x000000014156FAB4
Exception_14156FAB4::Exception_14156FAB4(const Exception_14156FAB4& other)
    : sub_0000000140B18D70_Exception(other)
{
    pVtbl = g_00000001415E8370;
}
