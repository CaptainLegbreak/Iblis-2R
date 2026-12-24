// Throws a "Null_RNG called" error.

class String_00000001407529B0
{
public:
    String_00000001407529B0(const char* szText);   // 0x00000001407529B0

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class NotImplemented_1413B9970
{
public:
    NotImplemented_1413B9970(const String_00000001407529B0& sMessage);   // 0x00000001413B9970

    void* pVtable;
    int nErrorType;
    String_00000001407529B0 sWhat;
};

extern _ThrowInfo g_0000000141897268;   // 0x0000000141897268

// 0x00000001413D9930
void sub_00000001413D9930()
{
    String_00000001407529B0 sMessage("Null_RNG called");
    NotImplemented_1413B9970 tError(sMessage);
    _CxxThrowException(&tError, &g_0000000141897268);
}
