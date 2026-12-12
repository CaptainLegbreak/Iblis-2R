// 0x000000014156FA78  copy constructor of an exception derived from std::exception

struct __std_exception_data
{
    const char* _What;  // 0x00
    bool _DoFree;       // 0x08
};

extern "C" void __std_exception_copy(const __std_exception_data* pFrom, __std_exception_data* pTo);

extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
extern void* g_00000001415E8388[];   // 0x00000001415E8388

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

struct Exception_14156FA78 : sub_0000000140B18D70_Exception
{
    Exception_14156FA78(const Exception_14156FA78& other);
};

// 0x000000014156FA78
Exception_14156FA78::Exception_14156FA78(const Exception_14156FA78& other)
    : sub_0000000140B18D70_Exception(other)
{
    pVtbl = g_00000001415E8388;
}
