// Throws a "Null_RNG called" error.

class String_00000001407C3580
{
public:
    String_00000001407C3580(const char* szText);   // 0x00000001407C3580

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class NotImplemented_141447FB0
{
public:
    NotImplemented_141447FB0(const String_00000001407C3580& sMessage);   // 0x0000000141447FB0

    void* pVtable;
    int nErrorType;
    String_00000001407C3580 sWhat;
};

extern _ThrowInfo g_0000000141985BF8;   // 0x0000000141985BF8

// 0x0000000141467F70
void sub_0000000141467F70()
{
    String_00000001407C3580 sMessage("Null_RNG called");
    NotImplemented_141447FB0 tError(sMessage);
    _CxxThrowException(&tError, &g_0000000141985BF8);
}
