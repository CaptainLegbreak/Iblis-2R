// Constructor: clears the object's lists and counters, creates its auto-reset event, resets its state with the
// shared reset function and clears the 8-byte aligned block at the end.
#include <new>
typedef void* HANDLE;
typedef int BOOL;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventW(void* lpEventAttributes, BOOL bManualReset, BOOL bInitialState, const wchar_t* lpName);

struct Object_140EDFD30;
void sub_0000000140EDFD30(Object_140EDFD30* pThis);   // 0x0000000140EDFD30

struct List_140EDF990
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    int nUnused;                            // 0x10
    int nCount;                             // 0x14
};

struct Block_140EDF990
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;

    Block_140EDF990() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr) {}
};

struct Object_140EDF990
{
    List_140EDF990 aLists[4];               // 0x00
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    bool b88;                               // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    HANDLE hEvent;                          // 0xA0
    volatile int nA8;                       // 0xA8 (non-original: volatile keeps its store after the event handle's)
    char padAC[0xC0 - 0xAC];
    void* apC0[13];                         // 0xC0
    char pad128[0x138 - 0x128];
    char aBlock[sizeof(Block_140EDF990) + 7];   // 0x138

    Object_140EDF990();
};

// 0x0000000140EDF990
Object_140EDF990::Object_140EDF990()
{
    b88 = true;
    for (int i = 0; i < 4; ++i)
    {
        aLists[i].pFirst = nullptr;
        aLists[i].pLast = nullptr;
        aLists[i].nCount = 0;
    }
    p60 = nullptr;
    p68 = nullptr;
    p70 = nullptr;
    p78 = nullptr;
    n84 = 0;
    p90 = nullptr;
    p98 = nullptr;
    HANDLE hNew = CreateEventW(nullptr, 0, 0, nullptr);
    hEvent = hNew;
    nA8 = 1;
    for (int i = 0; i < 13; ++i)
        apC0[i] = nullptr;
    sub_0000000140EDFD30((Object_140EDFD30*)this);
    new ((void*)(((unsigned long long)aBlock + 7) & ~7ull)) Block_140EDF990;
}
