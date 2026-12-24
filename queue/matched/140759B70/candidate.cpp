#include <new>
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014152B530();   // 0x000000014152B530

struct String_14075AEF0
{
    char bFlag;                             // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[0x20];                     // 0x20

    String_14075AEF0();   // 0x000000014075AEF0
};

struct Record_140759B70
{
    String_14075AEF0 tName;                 // 0x00
    char unk0x40[0xE0];                     // 0x40
};

struct Buffer_140759B70
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: pData is the local storage
    void* aLocal[16];                       // 0x18

    Buffer_140759B70() { pData = aLocal; nCapacity = 0x8000000000000010ull; nCount = 0; }
};

struct Function_140759B70
{
    unsigned long long aWords[5];           // 0x00, the first is a tag

    Function_140759B70() : aWords{} { aWords[0] = 1; }
};

struct State_140759B70
{
    Buffer_140759B70 tValues;               // 0x000
    Record_140759B70 aRecords[4];           // 0x098
    Function_140759B70 tFirst;              // 0x518
    Function_140759B70 tSecond;             // 0x540
    bool b568;                              // 0x568
    bool b569;                              // 0x569

    State_140759B70() : b568(false), b569(false) {}
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the constructor's first stores in the image data, where the original makes them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit,
// 0x000000014152B530, which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern State_140759B70 g_0000000141F78950;   // 0x0000000141F78950
extern int g_0000000141F78940;   // 0x0000000141F78940

// Returns the registry of four records, made on the first call.
// 0x0000000140759B70
State_140759B70* sub_0000000140759B70()
{
    if (g_0000000141F78940 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F78940);
        if (g_0000000141F78940 == -1)
        {
            new (&g_0000000141F78950) State_140759B70();
            atexit(sub_000000014152B530);
            crt::_Init_thread_footer(&g_0000000141F78940);
        }
    }
    return &g_0000000141F78950;
}
