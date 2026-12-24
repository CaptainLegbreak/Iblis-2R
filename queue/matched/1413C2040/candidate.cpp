extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

class String_00000001407529B0
{
public:
    // Inlined across files (LTCG).
    String_00000001407529B0(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }

    String_00000001407529B0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Named_1413C2040
{
public:
    String_00000001407529B0 GetName() const;

    char pad00[0x28];                       // 0x00
    const char* szName;                     // 0x28
};

// 0x00000001413C2040
String_00000001407529B0 Named_1413C2040::GetName() const
{
    return String_00000001407529B0(szName);
}
