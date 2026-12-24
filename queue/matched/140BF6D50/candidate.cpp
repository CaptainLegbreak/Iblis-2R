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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140BA70B0(void* pThis, int nState);   // 0x0000000140BA70B0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
extern const char g_00000001416A4198[];   // 0x00000001416A4198

struct String_140BF6D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String_140BF6D50()
    {
        nSize = 0; pData = aBuffer; aBuffer[0] = 0; nCapacity = 0x8000000000000010ull;
        Resize(0);
    }
    void Resize(unsigned long long n)
    {
        ((String_1400357E0*)this)->reserve(n);
        pData[n] = 0;
        nSize = n;
    }
};

struct RequestBase_140BF6D50
{
    const void* pVtbl;                      // 0x00
    int nRefs;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    explicit RequestBase_140BF6D50(const void* pTable) : nRefs(1), p10(nullptr), p18(nullptr), p20(nullptr), n28(0)
    {
        pVtbl = pTable;
    }
};
struct Request_140BF6D50 : RequestBase_140BF6D50
{
    bool b30;                               // 0x30
    bool b31;                               // 0x31
    String_140BF6D50 tName;                 // 0x38
    int n68;                                // 0x68

    Request_140BF6D50() : RequestBase_140BF6D50(g_00000001416A4198)
    {
        n68 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct IDeletable_140BF6D50
{
    virtual void Delete(unsigned int nFlags);
};

struct IFeature_140BF6D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual char IsEnabled();
};

struct Owner_140BF6D50
{
    char pad0x00[0x18];
    int nState;                             // 0x18
    char pad0x1C[0x40 - 0x1C];
    Request_140BF6D50* pRequest;            // 0x40
    char pad0x48[8];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52

    void sub_0000000140BF6D50(void* pStates);
};

// Starts over: resets the three states and makes a fresh request.
// 0x0000000140BF6D50
void Owner_140BF6D50::sub_0000000140BF6D50(void* pStates)
{
    sub_0000000140BA70B0(pStates, 3);
    sub_0000000140BA70B0(pStates, 0);
    sub_0000000140BA70B0(pStates, 1);
    Request_140BF6D50* pNew = new Request_140BF6D50();
    Request_140BF6D50* pOld = pRequest;
    pRequest = pNew;
    if (pOld)
        reinterpret_cast<IDeletable_140BF6D50*>(pOld)->Delete(1);
    Request_140BF6D50* p = pRequest;
    nState = 1;
    b50 = false;
    b51 = false;
    b52 = false;
    sub_0000000140B8B7B0();
    p->b30 = reinterpret_cast<IFeature_140BF6D50*>((char*)sub_0000000140B8B7B0() + 0x5085B8)->IsEnabled() != 0;
    p->b31 = true;
}
