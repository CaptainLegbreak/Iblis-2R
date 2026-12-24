void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct String_1412DD530
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast);   // 0x00000001412DD530

extern const char g_0000000141711990[];   // 0x0000000141711990
extern const char g_00000001417350B0[];   // 0x00000001417350B0

// MSVC std::string layout: frees a heap buffer and leaves the string empty in its inline buffer.
struct StdString_1412DA040
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    ~StdString_1412DA040()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

// MSVC std::vector<std::string> layout.
struct StringVector_1412DA040
{
    String_1412DD530* pFirst;               // 0x00
    String_1412DD530* pLast;                // 0x08
    String_1412DD530* pEnd;                 // 0x10

    ~StringVector_1412DA040()
    {
        if (pFirst)
        {
            sub_00000001412DD530(pFirst, pLast);
            sub_0000000140752EC0(pFirst, (unsigned long long)(pEnd - pFirst) * sizeof(String_1412DD530));
            pFirst = nullptr;
            pLast = nullptr;
            pEnd = nullptr;
        }
    }
};

struct Base_1412DA040
{
    const void* pVtbl;                      // 0x00

    ~Base_1412DA040()
    {
        pVtbl = g_00000001417350B0;
    }
};

struct Object_1412DA040 : Base_1412DA040
{
    StringVector_1412DA040 tNames;          // 0x08
    StdString_1412DA040 tFirst;             // 0x20
    StdString_1412DA040 tSecond;            // 0x40

    ~Object_1412DA040();
};

// 0x00000001412DA040
Object_1412DA040::~Object_1412DA040()
{
    pVtbl = g_0000000141711990;
}
