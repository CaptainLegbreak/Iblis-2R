void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

struct String_14136BD90
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast);   // 0x000000014136BD90

extern const char g_00000001417FED10[];   // 0x00000001417FED10
extern const char g_0000000141821D68[];   // 0x0000000141821D68

// MSVC std::string layout: frees a heap buffer and leaves the string empty in its inline buffer.
struct StdString_141368A10
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    ~StdString_141368A10()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

// MSVC std::vector<std::string> layout.
struct StringVector_141368A10
{
    String_14136BD90* pFirst;               // 0x00
    String_14136BD90* pLast;                // 0x08
    String_14136BD90* pEnd;                 // 0x10

    ~StringVector_141368A10()
    {
        if (pFirst)
        {
            sub_000000014136BD90(pFirst, pLast);
            sub_00000001407C3A90(pFirst, (unsigned long long)(pEnd - pFirst) * sizeof(String_14136BD90));
            pFirst = nullptr;
            pLast = nullptr;
            pEnd = nullptr;
        }
    }
};

struct Base_141368A10
{
    const void* pVtbl;                      // 0x00

    ~Base_141368A10()
    {
        pVtbl = g_0000000141821D68;
    }
};

struct Object_141368A10 : Base_141368A10
{
    StringVector_141368A10 tNames;          // 0x08
    StdString_141368A10 tFirst;             // 0x20
    StdString_141368A10 tSecond;            // 0x40

    ~Object_141368A10();
};

// 0x0000000141368A10
Object_141368A10::~Object_141368A10()
{
    pVtbl = g_00000001417FED10;
}
