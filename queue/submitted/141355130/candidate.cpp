struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
namespace classic { namespace protocol { namespace external { namespace v1 { namespace game_management {
struct GameMatchmakeRequest
{
    GameMatchmakeRequest();   // 0x000000014134D330
};
} } } } }

#include <new>

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141355130
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    unsigned char aStorage[0x80]; // 0x10

    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

    RefCountObj_141355130()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        new (aStorage) classic::protocol::external::v1::game_management::GameMatchmakeRequest;
    }
};

struct SharedPtr_141355130
{
    void* pObject;
    RefCountObj_141355130* pRep;
};

struct Factory_141355130
{
    SharedPtr_141355130 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141355130
SharedPtr_141355130 Factory_141355130::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x90, 0x10);
    RefCountObj_141355130* pRep = new (pMemory) RefCountObj_141355130;
    SharedPtr_141355130 tResult;
    tResult.pRep = pRep;
    tResult.pObject = pRep->aStorage;
    return tResult;
}
