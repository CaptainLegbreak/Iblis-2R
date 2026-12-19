// Small-buffer string constructor from a C string.
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

class String_00000001407C3580
{
public:
    String_00000001407C3580(const char* szText);
    String_00000001407C3580* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x00000001407C3580
String_00000001407C3580::String_00000001407C3580(const char* szText)
    : nSize(0), nCapacity(15)
{
    aBuffer[0] = 0;
    Assign(szText, strlen(szText));
}
