extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

class String_00000001407C3580
{
public:
    // Inlined across files (LTCG).
    String_00000001407C3580(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }

    String_00000001407C3580* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Named_141450720
{
public:
    String_00000001407C3580 GetName() const;

    char pad00[0x10];                       // 0x00
    const char* szName;                     // 0x10
};

// 0x0000000141450720
String_00000001407C3580 Named_141450720::GetName() const
{
    return String_00000001407C3580(szName);
}
