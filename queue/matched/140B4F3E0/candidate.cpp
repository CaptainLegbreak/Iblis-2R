// iblis: std:c++17
bool sub_0000000140B50880(const char** ppCursor, const char* pEnd, unsigned char* pOut);   // 0x0000000140B50880
extern const char g_00000001417174C0[];   // 0x00000001417174C0
void sub_0000000140BD1C10(char const *, int, char const *, int, char const *, ...);   // 0x0000000140BD1C10

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140B4F3E0
bool sub_0000000140B4F3E0(long long nArg1, long long nArg2, long long nArg3, long long nArg4)
{
    char cValue1;
    long long nValue1;

    cValue1 = sub_0000000140B50880((const char**)nArg2, (const char*)nArg3, (unsigned char*)nArg4);
    if (cValue1 == 0)
    {
        sub_0000000140BD1C10("tact", 4, g_00000001417174C0, 0, "Invalid build config. Missing or invalid C-Key value for manfiest key '%s'.", nArg1);
        nValue1 = 0;
    }
    else
    {
        cValue1 = sub_0000000140B50880((const char**)nArg2, (const char*)nArg3, (unsigned char*)(nArg4 + 0x14));
        if (cValue1 == 0)
        {
            sub_0000000140BD1C10("tact", 4, g_00000001417174C0, 0, "Invalid build config. Missing or invalid E-Key value for manfiest key '%s'.", nArg1);
            nValue1 = 0;
        }
        else
        {
            nValue1 = 1;
        }
    }
    return nValue1 != 0;
}
