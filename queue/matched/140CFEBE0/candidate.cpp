// The CalibrationPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014179A168[];   // 0x000000014179A168

struct CalibrationPanel_0000000140CFEBE0 : EnumType_000000014014D5A0
{
    CalibrationPanel_0000000140CFEBE0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179A168;
    }
    ~CalibrationPanel_0000000140CFEBE0()
    {
        pVtbl = g_000000014179A168;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401F0850
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401F0850
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401F0850 tSize;           // 0x20
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A property's kind (int 0, bool 1, float 2, string 3). In the original this is a per-type function of another file that
// the link inlined, after the compiler had moved the constant part of the table to static data: everything from here on
// is stored at run time. non-original: the test on the next name's address stands for that call and leaves no code.
__forceinline int RuntimeKind(int nKind, const char* szNext)
{
    if ((unsigned long long)szNext & 3)
        _ReadWriteBarrier();
    return nKind;
}

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x0000000140CFEBE0
EnumType_000000014014D5A0* sub_0000000140CFEBE0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "saveAndClosePosition"), 0x1A8, nullptr, { 0x28, -1, -1 } },
        { "saveAndClosePosition", 4, 0x1D0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "continuePosition", 4, 0x1D8, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static CalibrationPanel_0000000140CFEBE0 s_tType("CalibrationPanel", ((long long)sub_0000000140665A70((const char*)("OptionsPanel"))), s_aProperties);
    return &s_tType;
}
