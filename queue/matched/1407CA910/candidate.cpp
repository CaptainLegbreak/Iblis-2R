#include <new>
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B9CD0();   // 0x00000001415B9CD0

struct String_1407CBBE0
{
    char bFlag;                             // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[0x20];                     // 0x20

    String_1407CBBE0();   // 0x00000001407CBBE0
};

struct Record_1407CA910
{
    String_1407CBBE0 tName;                 // 0x00
    char unk0x40[0xE0];                     // 0x40
};

struct Buffer_1407CA910
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: pData is the local storage
    void* aLocal[16];                       // 0x18

    Buffer_1407CA910() { pData = aLocal; nCapacity = 0x8000000000000010ull; nCount = 0; }
};

struct Function_1407CA910
{
    unsigned long long aWords[5];           // 0x00, the first is a tag

    Function_1407CA910() : aWords{} { aWords[0] = 1; }
};

struct State_1407CA910
{
    Buffer_1407CA910 tValues;               // 0x000
    Record_1407CA910 aRecords[4];           // 0x098
    Function_1407CA910 tFirst;              // 0x518
    Function_1407CA910 tSecond;             // 0x540
    bool b568;                              // 0x568
    bool b569;                              // 0x569

    State_1407CA910() : b568(false), b569(false) {}
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the constructor's first stores in the image data, where the original makes them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit,
// 0x00000001415B9CD0, which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern State_1407CA910 g_0000000142067F40;   // 0x0000000142067F40
extern int g_0000000142067F30;   // 0x0000000142067F30

// Returns the registry of four records, made on the first call.
// 0x00000001407CA910
State_1407CA910* sub_00000001407CA910()
{
    if (g_0000000142067F30 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142067F30);
        if (g_0000000142067F30 == -1)
        {
            new (&g_0000000142067F40) State_1407CA910();
            atexit(sub_00000001415B9CD0);
            crt::_Init_thread_footer(&g_0000000142067F30);
        }
    }
    return &g_0000000142067F40;
}
