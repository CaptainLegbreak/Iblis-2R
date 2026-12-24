extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)
class String_1412C7210
{
public:
    String_1412C7210(const char* szText, unsigned long long nLength);   // 0x0000000140B46F70
    String_1412C7210(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_1412C7210* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

const char* _Syserror_map(int nError);   // 0x00000001414B9D9C

class IostreamCategory_1412C7210
{
public:
    String_1412C7210 Message(int nError) const;
};

// 0x00000001412C7210
String_1412C7210 IostreamCategory_1412C7210::Message(int nError) const
{
    if (nError == 1)
        return String_1412C7210("iostream stream error", 21);
    return String_1412C7210(_Syserror_map(nError));
}
