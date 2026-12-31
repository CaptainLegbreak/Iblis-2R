# lib2(v, T, style): counted reference classes; style 'lock' (both fields cleared when expired), 'held' (object only cleared)
def lib2(v,T='void',dt=None,named='C'):
    return '''#include <intrin.h>
#include <atomic>
#include <iso646.h>

// A shared object's reference counts.
struct RefCount_V
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange((long*)&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    bool AddRefIfUsedOnce()
    {
        int nCount = nUses;
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    void Release()
    {
        if ({{U:nUses-- == 1||nUses.fetch_sub(1) == 1||--nUses == 0}})
        {
            Destroy();
            if ({{W:nWeaks-- == 1||nWeaks.fetch_sub(1) == 1||nWeaks.fetch_sub(1) - 1 == 0||--nWeaks == 0}})
                DeleteThis();
        }
    }
};

struct WeakRef_V
{
    T* pObject;                             // 0x00
    RefCount_V* pRep;                       // 0x08
};

struct Shared_V
{
    T* pObject;                             // 0x00
    RefCount_V* pRep;                       // 0x08

    Shared_V() : pObject(nullptr), pRep(nullptr) {}
    Shared_V(const WeakRef_V& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~Shared_V()
    {
        {{if (pRep)
            pRep->Release();||if (pRep and {{U}})
        {
            RefCount_V* const p = pRep;
            p->Destroy();
            if ({{W}})
                pRep->DeleteThis();
        }}}
    }
    T* Get() const { return pObject; }
};

inline Shared_V Lock(const WeakRef_V& tWeak)
{
    Shared_V t;
    {{t.pRep = tWeak.pRep;
    if (t.pRep)
    {
        if (t.pRep->AddRefIfUsed())
            t.pObject = tWeak.pObject;
        else
            t.pRep = nullptr;
    }||if (tWeak.pRep && tWeak.pRep->AddRefIfUsed())
    {
        t.pObject = tWeak.pObject;
        t.pRep = tWeak.pRep;
    }}}
    return t;
}

'''.replace('        }}}\n    }\n    T*','        } }}\n    }\n    T*').replace('    }}}\n    return t','    } }}\n    return t').replace('and {{U}}','and U_(pRep)').replace('{{W}}','W_(p)').replace('struct Shared_V\n',
'''inline bool U_(RefCount_V* p) { return {{U:p->nUses-- == 1||p->nUses.fetch_sub(1) == 1||--p->nUses == 0}}; }
inline bool W_(RefCount_V* p) { return {{W:p->nWeaks-- == 1||p->nWeaks.fetch_sub(1) == 1||p->nWeaks.fetch_sub(1) - 1 == 0||--p->nWeaks == 0}}; }
struct Shared_V
''').replace('T* ',T+'* ').replace('_V','_'+v)
