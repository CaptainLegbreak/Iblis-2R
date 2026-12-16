extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)
class String_1413528B0
{
public:
    String_1413528B0(const char* szText, unsigned long long nLength);   // 0x0000000140BC12B0
    String_1413528B0(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_1413528B0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

const char* sub_00000001415483DC(int nError);   // 0x00000001415483DC

class IostreamCategory_1413528B0
{
public:
    String_1413528B0 Message(int nError) const;
};

// 0x00000001413528B0
String_1413528B0 IostreamCategory_1413528B0::Message(int nError) const
{
    if (nError == 1)
        return String_1413528B0("iostream stream error", 21);
    return String_1413528B0(sub_00000001415483DC(nError));
}
