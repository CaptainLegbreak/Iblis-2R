// Throws a "Message recovery not supported" error.

class String_00000001407C3580
{
public:
    String_00000001407C3580(const char* szText);   // 0x00000001407C3580

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class InvalidArgument_141443E80
{
public:
    InvalidArgument_141443E80(const String_00000001407C3580& sMessage);   // 0x0000000141443E80

    void* pVtable;
    int nErrorType;
    String_00000001407C3580 sWhat;
};

extern _ThrowInfo g_00000001419855B0;   // 0x00000001419855B0

// 0x0000000141453640
void sub_0000000141453640()
{
    String_00000001407C3580 sMessage("Message recovery not supported");
    InvalidArgument_141443E80 tError(sMessage);
    _CxxThrowException(&tError, &g_00000001419855B0);
}
