extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* pAttributes, int bManualReset, int bInitialState, const wchar_t* szName);

struct State_140EDBC20;
void sub_0000000140EDBC20(State_140EDBC20* pThis);   // 0x0000000140EDBC20

// A buffer with its size and capacity.
struct Buffer_140EDB9A0
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    int nUnk10;                         // 0x10
    int nCapacity;                      // 0x14

    Buffer_140EDB9A0() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Shared_140EDB9A0;

#pragma pack(push, 4)
// The loader state (its destructor is 0x140EDBA60).
struct Loader_140EDB9A0
{
    Buffer_140EDB9A0 tBuffer00;         // 0x00
    Buffer_140EDB9A0 tBuffer18;         // 0x18
    Buffer_140EDB9A0 tBuffer30;         // 0x30
    void* p48;                          // 0x48
    unsigned long long n50;             // 0x50
    int n58;                            // 0x58
    unsigned long long n5C;             // 0x5C
    char unk0x64[4];
    Shared_140EDB9A0* pShared68;        // 0x68
    unsigned long long n70;             // 0x70
    unsigned long long n78;             // 0x78
    void* p80;                          // 0x80
    unsigned long long n88;             // 0x88
    void* p90;                          // 0x90
    unsigned long long n98;             // 0x98
    void* pA0;                          // 0xA0
    unsigned long long nA8;             // 0xA8
    void* pB0;                          // 0xB0
    unsigned long long nB8;             // 0xB8
    Shared_140EDB9A0* pSharedC0;        // 0xC0
    void* hEvent;                       // 0xC8
    volatile long nReady;               // 0xD0

    Loader_140EDB9A0();
};
#pragma pack(pop)

// Constructor: empty buffers and references, a new auto-reset event, then the counts are reset.
// 0x0000000140EDB9A0
Loader_140EDB9A0::Loader_140EDB9A0()
    : p48(nullptr), n50(0), n58(1), n5C(0), pShared68(nullptr), n70(0), n78(0), p80(nullptr), n88(0),
      p90(nullptr), n98(0), pA0(nullptr), nA8(0), pB0(nullptr), nB8(0), pSharedC0(nullptr)
{
    hEvent = CreateEventW(nullptr, 0, 0, nullptr);
    nReady = 1;
    sub_0000000140EDBC20((State_140EDBC20*)this);
}
