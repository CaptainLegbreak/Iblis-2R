#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140C21D80(void* pThis, int nState);   // 0x0000000140C21D80
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
extern const char g_00000001417916F8[];   // 0x00000001417916F8

struct String_140C721A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String_140C721A0()
    {
        nSize = 0; pData = aBuffer; aBuffer[0] = 0; nCapacity = 0x8000000000000010ull;
        Resize(0);
    }
    void Resize(unsigned long long n)
    {
        sub_000000014005CEC0((String_140035890*)this, n);
        pData[n] = 0;
        nSize = n;
    }
};

struct RequestBase_140C721A0
{
    const void* pVtbl;                      // 0x00
    int nRefs;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    explicit RequestBase_140C721A0(const void* pTable) : nRefs(1), p10(nullptr), p18(nullptr), p20(nullptr), n28(0)
    {
        pVtbl = pTable;
    }
};
struct Request_140C721A0 : RequestBase_140C721A0
{
    bool b30;                               // 0x30
    bool b31;                               // 0x31
    String_140C721A0 tName;                 // 0x38
    int n68;                                // 0x68

    Request_140C721A0() : RequestBase_140C721A0(g_00000001417916F8)
    {
        n68 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct IDeletable_140C721A0
{
    virtual void Delete(unsigned int nFlags);
};

struct IFeature_140C721A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual char IsEnabled();
};

struct Owner_140C721A0
{
    char pad0x00[0x18];
    int nState;                             // 0x18
    char pad0x1C[0x40 - 0x1C];
    Request_140C721A0* pRequest;            // 0x40
    char pad0x48[8];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52

    void sub_0000000140C721A0(void* pStates);
};

// Starts over: resets the three states and makes a fresh request.
// 0x0000000140C721A0
void Owner_140C721A0::sub_0000000140C721A0(void* pStates)
{
    sub_0000000140C21D80(pStates, 3);
    sub_0000000140C21D80(pStates, 0);
    sub_0000000140C21D80(pStates, 1);
    Request_140C721A0* pNew = new Request_140C721A0();
    Request_140C721A0* pOld = pRequest;
    pRequest = pNew;
    if (pOld)
        reinterpret_cast<IDeletable_140C721A0*>(pOld)->Delete(1);
    Request_140C721A0* p = pRequest;
    nState = 1;
    b50 = false;
    b51 = false;
    b52 = false;
    sub_0000000140C062C0();
    p->b30 = reinterpret_cast<IFeature_140C721A0*>((char*)sub_0000000140C062C0() + 0x5085B8)->IsEnabled() != 0;
    p->b31 = true;
}
