// iblis: std:c++17
// Looks the name's entity up in the group's table, starting at the place the last look-up stopped, then points the
// entity's resource component at the file and, while it isn't loaded, marks the entity as waiting for it.
struct Resource_14090A460
{
    char pad000[0xC8];
    unsigned char nState;                   // 0xC8, 4: loaded
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void Release(void* pMember);   // 0x0000000140950CC0

// A counted reference to a resource.
struct ResourceRef_14090A460
{
    Resource_14090A460* p;                  // 0x00
    ~ResourceRef_14090A460()
    {
        if (p)
            Release(p);
    }
    ResourceRef_14090A460& operator=(ResourceRef_14090A460&& t)
    {
        if (p)
            Release(p);
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
class Manager_140845570
{
public:
    ResourceRef_14090A460 Open(const char* szPath);   // 0x0000000140845570
};
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Registry_1401B15C0;
struct Component_14087CB40
{
    ResourceRef_14090A460 tResource;        // 0x00
};
Component_14087CB40* sub_000000014087CB40(Registry_1401B15C0* pRegistry, unsigned int nEntity);   // 0x000000014087CB40
struct Delegate_14090A460
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                        // 0x08
};
struct Pool_1401B15C0
{
    char pad00[0x38];
    Delegate_14090A460* pBegin;             // 0x38
    Delegate_14090A460* pEnd;               // 0x40
};
Pool_1401B15C0& sub_00000001405AC330(Registry_1401B15C0* pRegistry);   // 0x00000001405AC330
void sub_00000001405394F0(Pool_1401B15C0* pPool, int nEntity);   // 0x00000001405394F0

struct Entry_14090A460
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_14090A460
{
    Entry_14090A460* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_14090A460* begin() const { return pData; }
    Entry_14090A460* end() const { return &pData[nSize]; }
};
struct Group_14090A460
{
    void* p00;                              // 0x00
    Registry_1401B15C0* pRegistry;          // 0x08
    Span_14090A460 tEntries;                // 0x10
};
struct World_14090A460
{
    void* p00;                              // 0x00
    Registry_1401B15C0* pRegistry;          // 0x08
};

// The captures of the function object.
struct Lambda_14090A460
{
    Group_14090A460& tGroup;                // 0x00
    Entry_14090A460*& pCursor;              // 0x08
    World_14090A460*& pWorld;               // 0x10

    void sub_000000014090A460(const unsigned int& nKey, const char* const& szPath) const;
};

template <class I, class P> __forceinline I FindIf(I pFirst, I pLast, P tPred)
{
    for (; pFirst != pLast; ++pFirst)
        if (tPred(*pFirst))
            return pFirst;
    return pLast;
}
struct Pred_14090A460
{
    const unsigned int& nKey;
    bool operator()(const Entry_14090A460& t) const { return t.nKey == nKey; }
};
template <class P> inline Entry_14090A460* Find(Span_14090A460& t, Entry_14090A460*& pCursor, P tPred)
{
    Entry_14090A460* const pEnd = t.end();
    for (Entry_14090A460* p = pCursor; p != t.end(); ++p) if (tPred(*p)) return p; for (Entry_14090A460* p = t.begin(); p != pCursor; ++p) if (tPred(*p)) return p; return t.end();
}
inline void Emplace(Registry_1401B15C0* pRegistry, unsigned int nEntity)
{
    Pool_1401B15C0* pPool = &sub_00000001405AC330(pRegistry);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14090A460* pEnd = pPool->pEnd;
    for (Delegate_14090A460* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
}
inline unsigned char State(const Resource_14090A460* p)
{
    _ReadWriteBarrier();
    const unsigned char n = p->nState;
    _ReadWriteBarrier();
    return n;
}

// 0x000000014090A460
void Lambda_14090A460::sub_000000014090A460(const unsigned int& nKey, const char* const& szPath) const
{
    Group_14090A460& g = tGroup;
    Entry_14090A460* pFound = Find(g.tEntries, pCursor, Pred_14090A460{ nKey });
    if (pFound == tGroup.tEntries.end())
        return;
    pCursor = pFound;
    const unsigned int nEntity = pFound->nEntity;
    Component_14087CB40* pComponent = sub_000000014087CB40(tGroup.pRegistry, nEntity);
    World_14090A460*& pTarget = pWorld;
    pComponent->tResource = ((Manager_140845570*)((char*)sub_000000014085BA30() + 0xEDF8))->Open(szPath);
    if (pComponent->tResource.p && State(pComponent->tResource.p) != 4)
        Emplace(pTarget->pRegistry, nEntity);
}
