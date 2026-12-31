// Constructor: clears the object's lists and counters, creates its auto-reset event, resets its state with the
// shared reset function and clears the 8-byte aligned block at the end.
#include <new>
typedef void* HANDLE;
typedef int BOOL;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* lpEventAttributes, BOOL bManualReset, BOOL bInitialState, const char* lpName);

struct Object_140E657A0;
void sub_0000000140E657A0(Object_140E657A0* pThis);   // 0x0000000140E657A0
// iblis: differs the same record under this unit's own type name

struct List_140E654D0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    int nUnused;                            // 0x10
    int nCount;                             // 0x14

    List_140E654D0() : pFirst(nullptr), pLast(nullptr), nCount(0) {}
};

struct Block_140E654D0
{
    void* p00;
    void* p08;
    void* p10;

    Block_140E654D0() : p00(nullptr), p08(nullptr), p10(nullptr) {}
};

// An auto-reset event and the flag that goes with it; 0x140E66560 sets the flag with a locked exchange.
struct Event_140E654D0
{
    HANDLE hEvent;                          // 0x00
    long volatile nReady;                   // 0x08

    Event_140E654D0() : hEvent(CreateEventA(nullptr, 0, 0, nullptr)), nReady(1) {}
};

struct Object_140E654D0
{
    List_140E654D0 t00;                     // 0x00
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    List_140E654D0 t28;                     // 0x28
    List_140E654D0 t40;                     // 0x40
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    bool b68;                               // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    int n80;                                // 0x80
    void* p88;                              // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    void* pA0;                              // 0xA0
    void* pA8;                              // 0xA8
    void* pB0;                              // 0xB0
    int nB8;                                // 0xB8
    void* pC0;                              // 0xC0
    void* pC8;                              // 0xC8
    char aUnkD0[8];
    Event_140E654D0 tEvent;                 // 0xD8
    void* pE8;                              // 0xE8
    void* pF0;                              // 0xF0
    char aUnkF8[0x108 - 0xF8];
    char aBlock[sizeof(Block_140E654D0) + 7];   // 0x108

    Object_140E654D0();
};

// 0x0000000140E654D0
Object_140E654D0::Object_140E654D0()
    : p18(nullptr), p20(nullptr), p58(nullptr), p60(nullptr), b68(true), p70(nullptr), p78(nullptr), n80(0), p88(nullptr), p90(nullptr),
      p98(nullptr), pA0(nullptr), pA8(nullptr), pB0(nullptr), nB8(0), pC0(nullptr), pC8(nullptr), pE8(nullptr), pF0(nullptr)
{
    sub_0000000140E657A0((Object_140E657A0*)this);
    new ((void*)(((unsigned long long)aBlock + 7) & ~7ull)) Block_140E654D0;
}
