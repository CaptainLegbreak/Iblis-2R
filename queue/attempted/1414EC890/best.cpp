extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#include <new>
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern void* g_00000001418210E0[];   // 0x00000001418210E0
int sub_00000001414DDBA0();   // 0x00000001414DDBA0
struct Table_1414FDA90;
unsigned long long sub_00000001414FDA90(Table_1414FDA90* p);   // 0x00000001414FDA90

enum EHeap_1414EC890 { kHeap };
__forceinline void* operator new(unsigned long long nSize, EHeap_1414EC890) noexcept { return GetAllocator()->Allocate(nSize, 16); }
__forceinline void operator delete(void*, EHeap_1414EC890) {}

struct Section_1414EC890 { char aData[0x28]; };
struct Lock_1414EC890
{
    Section_1414EC890* pSection;
    __forceinline Lock_1414EC890(Section_1414EC890& t) : pSection(&t) { EnterCriticalSection(&t); }
    __forceinline ~Lock_1414EC890() { LeaveCriticalSection(pSection); }
};

struct InlineString14151FA80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char pBuffer[0x10];                     // 0x18
};
// The notice that a connection closed: which fields are set, when and why.
struct Notice_1414EC890
{
    const void* pVTable;                    // 0x00
    InlineString14151FA80 Name;             // 0x08
    int nHas;                               // 0x30
    int n34;                                // 0x34
    unsigned int nTime;                     // 0x38
    unsigned int nCode;                     // 0x3C

    __forceinline Notice_1414EC890()
    {
        pVTable = (const void*)g_00000001418210E0;
        Name.pData = Name.pBuffer;
        Name.nSize = 0;
        Name.nCapacity = 0x800000000000000F;
        *Name.pData = 0;
        n34 = 0;
        nTime = 0;
        nCode = 0;
        memset(&nHas, 0, sizeof(nHas));
    }
    __forceinline void SetTime(unsigned int n) { nHas |= 1; nTime = n; }
    __forceinline void SetCode(unsigned int n) { nHas |= 2; nCode = n; }
};
struct Counted_1414EC890
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Notice_1414EC890 tNotice;               // 0x10

    __forceinline Counted_1414EC890() : nUses(1), nWeaks(1) { pVtbl = g_00000001417320F0; }
};
struct CountedVtbl_1414EC890
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
struct Shared_1414EC890
{
    Counted_1414EC890* p;

    __forceinline explicit Shared_1414EC890(Counted_1414EC890* q) : p(q) {}
    __forceinline Notice_1414EC890* Get() const { return &p->tNotice; }
    __forceinline ~Shared_1414EC890()
    {
        if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            ((CountedVtbl_1414EC890*)p)->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                ((CountedVtbl_1414EC890*)p)->DeleteThis();
        }
    }
};
static __forceinline Shared_1414EC890 MakeNotice(unsigned int nCode)
{
    Counted_1414EC890* pBlock[1];
    pBlock[0] = new (kHeap) Counted_1414EC890;
    Notice_1414EC890* const pNotice = &pBlock[0]->tNotice;
    pNotice->SetTime(GetTickCount());
    pNotice->SetCode(nCode);
    return Shared_1414EC890(pBlock[0]);
}

struct Part_1414EC890
{
    virtual void Slot0();
    virtual void Stop();                    // vtable + 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Close();                   // vtable + 0x30
};
struct State_1414EC890
{
    char pad00[0x10];
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
};
struct Flag_1414EC890
{
    char pad00[0x10];
    bool bClosed;                           // 0x10
};
struct Connection_1414EC890;
struct ConnectionVtbl_1414EC890
{
    void* apSlots[10];                      // 0x00
    void (*pfnSend)(Connection_1414EC890* pThis, Notice_1414EC890* pNotice);   // 0x50
};
struct Connection_1414EC890
{
    const ConnectionVtbl_1414EC890* pVtbl;  // 0x00
    char pad08[0x28 - 0x08];
    Section_1414EC890 tSection;             // 0x28
    State_1414EC890* p50;                   // 0x50
    char pad58[0x60 - 0x58];
    State_1414EC890* p60;                   // 0x60
    char pad68[0x90 - 0x68];
    Part_1414EC890* p90;                    // 0x90
    char pad98[0xA0 - 0x98];
    Part_1414EC890* pA0;                    // 0xA0
    char padA8[0xD0 - 0xA8];
    Flag_1414EC890* pD0;                    // 0xD0
    char padD8[0xF0 - 0xD8];
    Part_1414EC890* pF0;                    // 0xF0

    void sub_00000001414EC890(bool bNotify, unsigned int nCode);
};

// Closes the connection: tells the other side when and why if asked to, then stops its parts.
// 0x00000001414EC890
void Connection_1414EC890::sub_00000001414EC890(bool bNotify, unsigned int nCode)
{
    Lock_1414EC890 tLock(tSection);
    if (bNotify)
    {
        void (*const pfnSend)(Connection_1414EC890*, Notice_1414EC890*) = pVtbl->pfnSend;
        pfnSend(this, MakeNotice(nCode).Get());
        pF0->Stop();
    }
    p90->Close();
    pA0->Stop();
    const unsigned long long n10 = p50->n10;
    if (n10 || p60->n18)
    {
        if (n10)
        {
            if (sub_00000001414DDBA0())
                sub_00000001414DDBA0();
        }
        if (sub_00000001414FDA90((Table_1414FDA90*)p60))
        {
            if (sub_00000001414DDBA0())
                sub_00000001414DDBA0();
        }
    }
    pD0->bClosed = true;
}
