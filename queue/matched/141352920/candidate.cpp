#include <cstring>

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// The engine's small-buffer string (as 0x1407C3580 has it): the text lives in aBuffer up to 15 characters, else
// aBuffer holds the heap pointer.
class String_00000001407C3580
{
public:
    String_00000001407C3580(const char* szText) : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    ~String_00000001407C3580()
    {
        if (nCapacity >= 16)
            sub_00000001407C3A90(*(char**)aBuffer, nCapacity + 1);
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
    }
    String_00000001407C3580* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// An error code: the value and its category.
struct ErrorCode_141352920
{
    ErrorCode_141352920(const ErrorCode_141352920& tOther) { memcpy(this, &tOther, sizeof(*this)); }
    int nValue;
    const void* pCategory;
};

struct Error_141352920
{
    const void* pVtbl;
};

extern const void* g_00000001417FAC50[];   // 0x00000001417FAC50

void SystemError_140BC0FF0(Error_141352920* pThis, ErrorCode_141352920 tCode, const String_00000001407C3580& tMessage);   // 0x0000000140BC0FF0

// The derived error's constructor: the base gets the code and the message as a string, then the derived vtable.
inline Error_141352920* Impl_141352920(Error_141352920* pThis, const char* szMessage, ErrorCode_141352920 tCode)
{
    SystemError_140BC0FF0(pThis, tCode, String_00000001407C3580(szMessage));
    pThis->pVtbl = g_00000001417FAC50;
    return pThis;
}

// 0x0000000141352920
Error_141352920* sub_0000000141352920(Error_141352920* pThis, const char* szMessage, ErrorCode_141352920 tCode)
{
    return Impl_141352920(pThis, szMessage, tCode);
}
