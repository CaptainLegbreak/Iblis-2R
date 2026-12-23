extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct String_140823D10
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0x74];             // 0x18
};

extern void* g_0000000142068590;   // 0x0000000142068590
// iblis: differs the atexit destructor 0x1415BA960 sees only the data pointer; the whole string lives here
void sub_00000001415BA960();   // 0x00000001415BA960

struct Initializer_0000000140823D10
{
    Initializer_0000000140823D10()
    {
        (*(String_140823D10*)&g_0000000142068590).nSize = 0;
        (*(String_140823D10*)&g_0000000142068590).pData = (*(String_140823D10*)&g_0000000142068590).aBuffer;
        (*(String_140823D10*)&g_0000000142068590).nCapacity = 0x8000000000000073;
        atexit(sub_00000001415BA960);
    }
};

// Returns the shared empty string, setting it up on first use.
// 0x0000000140823D10
String_140823D10* sub_0000000140823D10()
{
    static Initializer_0000000140823D10 s_tInit;
    return ((String_140823D10*)&g_0000000142068590);
}
