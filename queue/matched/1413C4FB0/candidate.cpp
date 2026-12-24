// Throws a "No prefix" error.

class String_00000001407529B0
{
public:
    String_00000001407529B0(const char* szText);   // 0x00000001407529B0

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class InvalidArgument_1413B5840
{
public:
    InvalidArgument_1413B5840(const String_00000001407529B0& sMessage);   // 0x00000001413B5840

    void* pVtable;
    int nErrorType;
    String_00000001407529B0 sWhat;
};

extern _ThrowInfo g_0000000141896C80;   // 0x0000000141896C80

// 0x00000001413C4FB0
void sub_00000001413C4FB0()
{
    String_00000001407529B0 sMessage("No prefix");
    InvalidArgument_1413B5840 tError(sMessage);
    _CxxThrowException(&tError, &g_0000000141896C80);
}
