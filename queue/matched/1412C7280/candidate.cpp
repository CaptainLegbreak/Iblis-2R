#include <cstring>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// The engine's small-buffer string (as 0x1407529B0 has it): the text lives in aBuffer up to 15 characters, else
// aBuffer holds the heap pointer.
class String_00000001407529B0
{
public:
    String_00000001407529B0(const char* szText) : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    ~String_00000001407529B0()
    {
        if (nCapacity >= 16)
            sub_0000000140752EC0(*(char**)aBuffer, nCapacity + 1);
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
    }
    String_00000001407529B0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// An error code: the value and its category.
struct ErrorCode_1412C7280
{
    ErrorCode_1412C7280(const ErrorCode_1412C7280& tOther) { memcpy(this, &tOther, sizeof(*this)); }
    int nValue;
    const void* pCategory;
};

struct Error_1412C7280
{
    const void* pVtbl;
};

extern const void* g_000000014170CE20[];   // 0x000000014170CE20

void SystemError_140B46CB0(Error_1412C7280* pThis, ErrorCode_1412C7280 tCode, const String_00000001407529B0& tMessage);   // 0x0000000140B46CB0

// The derived error's constructor: the base gets the code and the message as a string, then the derived vtable.
inline Error_1412C7280* Impl_1412C7280(Error_1412C7280* pThis, const char* szMessage, ErrorCode_1412C7280 tCode)
{
    SystemError_140B46CB0(pThis, tCode, String_00000001407529B0(szMessage));
    pThis->pVtbl = g_000000014170CE20;
    return pThis;
}

// 0x00000001412C7280
Error_1412C7280* sub_00000001412C7280(Error_1412C7280* pThis, const char* szMessage, ErrorCode_1412C7280 tCode)
{
    return Impl_1412C7280(pThis, szMessage, tCode);
}
