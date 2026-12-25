// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

enum class Entity : unsigned int {};

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long n = nUses;
        while (n)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
};
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pCounts && Decrement(&pCounts->nUses) == 0)
        {
            RefCount* const p = pCounts;
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                pCounts->DeleteThis();
        }
    }
};
struct Text_140583A50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    Text_140583A50(const char* pText);   // 0x0000000140064800
    ~Text_140583A50();
};
struct Function_140583A50
{
    unsigned long long nTag;                // 0x00 (1: none)
    char aStorage[0x40];                    // 0x08

    Function_140583A50() : nTag(1) {}
    ~Function_140583A50();
};
// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_1407D53D0
{
    Text_140583A50 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140583A50 tOnLoaded;           // 0xC0

    Request_1407D53D0(const char* pText, unsigned char n) : sPath(pText), nPriority(n) {}
    Request_1407D53D0(const Request_1407D53D0& t);
    ~Request_1407D53D0();
};
struct Scene_140583A50
{
    char a00[0x10];
    const Entity* pEntities;                // 0x10
    unsigned long long nEntities;           // 0x18

    const Entity* begin() const { return pEntities; }
    const Entity* end() const { return pEntities + nEntities; }
};
Shared<Scene_140583A50> sub_0000000140587810(Request_1407D53D0 tRequest, int nMode);   // 0x0000000140587810
// iblis: differs the reference's type is known here: what it points to is the scene

struct Component_1407C1D70
{
    int n00;                                // 0x00
};
using Pool_1407C1D70 = entt::basic_storage<Entity, Component_1407C1D70>;
struct Registry_1407C1D70
{
    __forceinline Component_1407C1D70* TryGet(const Entity n)
    {
        Pool_1407C1D70* const p = &Assure();
        return p->contains(n) ? &p->get(n) : nullptr;
    }
    Pool_1407C1D70& Assure();   // 0x00000001407C1D70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Global_140583CC0
{
    unsigned int nState;                    // 0x00
    int nScreen;                            // 0x04
    Shared<Scene_140583A50> tCurrent;       // 0x08
    Shared<Scene_140583A50> tLoaded;        // 0x18
};
extern Global_140583CC0 g_0000000141D27930;   // 0x0000000141D27930
extern long g_0000000141D5BD1C;   // 0x0000000141D5BD1C

static inline bool IsReady(const Shared<Scene_140583A50>& tScene)
{
    if (tScene.pObject)
    {
        Registry_1407C1D70* const pRegistry = static_cast<Registry_1407C1D70*>(sub_000000014066B4D0());
        for (const Entity nEntity : *tScene.pObject)
        {
            const Component_1407C1D70* const p = pRegistry->TryGet(nEntity);
            if (p && p->n00 != 0)
                return false;
        }
    }
    return true;
}

// Tells whether the front end's screen has its scene loaded, with nothing in it still waiting.
// 0x0000000140583A50
bool sub_0000000140583A50()
{
    if (g_0000000141D27930.nState <= 1 || !g_0000000141D27930.tCurrent.pObject)
        return false;
    const char* szPath;
    switch (g_0000000141D27930.nScreen)
    {
    case 1: szPath = "data/hd/env/preset/ui/frontendAct2.json"; break;
    case 2: szPath = "data/hd/env/preset/ui/characterCreate.json"; break;
    case 3: szPath = "data/hd/env/preset/ui/lobby.json"; break;
    default: return false;
    }
    const Shared<Scene_140583A50> tScene = sub_0000000140587810(Request_1407D53D0(szPath, 100), 1);
    if (tScene.pObject && g_0000000141D27930.tLoaded.pObject == tScene.pObject
        && IsReady(g_0000000141D27930.tCurrent) && reinterpret_cast<const std::atomic<long>&>(g_0000000141D5BD1C).load() <= 0)
        return true;
    return false;
}
