// 0x000000014092A030  run a pass over every element with a scratch pool, with the "before" and "after"
// callbacks called around it
struct Context_140929C20;
struct Object_140929C20
{
    void Run(Context_140929C20** ppContext, void* pName);   // 0x0000000140929C20
    char pad0x00[0x88];
};

struct Context_14092A030
{
    void* p0;
    Context_14092A030(const Context_14092A030& o) : p0(o.p0) {}
};

struct Target_14092A030
{
    virtual void Destroy(int);
    virtual void Call(Context_14092A030&& tContext);
};

struct Callable_14092A030
{
    unsigned long long word;
    char storage[0x20];
    void Invoke(Context_14092A030 tContext) { Target()->Call(static_cast<Context_14092A030&&>(tContext)); }
    Target_14092A030* Target() { return (*(unsigned char*)&word & 1) ? (Target_14092A030*)(word & ~1ull) : (Target_14092A030*)this; }
};

struct D2Object1408E3440Strc
{
    void* p0;
    unsigned char b8;
    char pad0x09[0x10 - 0x09];
    short n10;
    void* p18;
    void* aPair[2];
};

struct Tail_1408E3390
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

struct Pool_1408E3390
{
    int nCount;
    D2Object1408E3440Strc* pItems;
    void* p10;
    bool b18;
    void* p20;
    void* p28;
    D2Object1408E3440Strc aItems[8];
    Tail_1408E3390 tTail;

    Pool_1408E3390();   // 0x00000001408E3390
};


struct Owner_14092A030
{
    Object_140929C20* pData;           // 0x00
    unsigned long long nCount;          // 0x08
    char pad0x10[0x348 - 0x10];
    Callable_14092A030 tBefore;         // 0x348
    Callable_14092A030 tAfter;          // 0x370
};

// 0x000000014092A030
void sub_000000014092A030(Owner_14092A030* pOwner, Context_14092A030* pContext)
{
    if (pOwner->tBefore.Target())
        pOwner->tBefore.Invoke(*pContext);
    for (Object_140929C20* pElement = pOwner->pData, *pEnd = pElement + pOwner->nCount; pElement != pEnd; ++pElement)
    {
        Pool_1408E3390 tPool;
        pElement->Run((Context_140929C20**)pContext, (void*)&tPool);
    }
    if (pOwner->tAfter.Target())
        pOwner->tAfter.Invoke(*pContext);
}
