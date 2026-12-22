// 0x000000014099CC70  run a pass over every element with a scratch pool, with the "before" and "after"
// callbacks called around it
struct Element_14099CC70
{
    char pad0x00[0x88];
};

struct Context_14099CC70
{
    void* p0;
    Context_14099CC70(const Context_14099CC70& o) : p0(o.p0) {}
};

struct Target_14099CC70
{
    virtual void Destroy(int);
    virtual void Call(Context_14099CC70&& tContext);
};

struct Callable_14099CC70
{
    unsigned long long word;
    char storage[0x20];
    void Invoke(Context_14099CC70 tContext) { Target()->Call(static_cast<Context_14099CC70&&>(tContext)); }
    Target_14099CC70* Target() { return (*(unsigned char*)&word & 1) ? (Target_14099CC70*)(word & ~1ull) : (Target_14099CC70*)this; }
};

struct D2Object140956170Strc
{
    void* p0;
    unsigned char b8;
    char pad0x09[0x10 - 0x09];
    short n10;
    void* p18;
    void* aPair[2];
};

struct Tail_1409560C0
{
    void* p0;
    unsigned char b8;
    char pad09[0x10 - 0x09];
    short n10;
    void* p18;
    int n20;
    char pad24[0x28 - 0x24];
    short n28;
    void* p30;
    bool b38;
};

struct Pool_1409560C0
{
    int nCount;
    D2Object140956170Strc* pItems;
    void* p10;
    bool b18;
    void* p20;
    void* p28;
    D2Object140956170Strc aItems[8];
    Tail_1409560C0 tTail;

    Pool_1409560C0();   // 0x00000001409560C0
};

void sub_000000014099C860(Element_14099CC70* pElement, Context_14099CC70* pContext, Pool_1409560C0* pPool);   // 0x000000014099C860

struct Owner_14099CC70
{
    Element_14099CC70* pData;           // 0x00
    unsigned long long nCount;          // 0x08
    char pad0x10[0x348 - 0x10];
    Callable_14099CC70 tBefore;         // 0x348
    Callable_14099CC70 tAfter;          // 0x370
};

// 0x000000014099CC70
void sub_000000014099CC70(Owner_14099CC70* pOwner, Context_14099CC70* pContext)
{
    if (pOwner->tBefore.Target())
        pOwner->tBefore.Invoke(*pContext);
    for (Element_14099CC70* pElement = pOwner->pData, *pEnd = pElement + pOwner->nCount; pElement != pEnd; ++pElement)
    {
        Pool_1409560C0 tPool;
        sub_000000014099C860(pElement, pContext, &tPool);
    }
    if (pOwner->tAfter.Target())
        pOwner->tAfter.Invoke(*pContext);
}
