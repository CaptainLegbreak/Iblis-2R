struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}

void* sub_000000014065E330();   // 0x000000014065E330

template <int N>
struct Ring_14065A480
{
    unsigned long long nRead;           // 0x00
    unsigned long long nWrite;          // 0x08

    int Count() const
    {
        return (int)((nWrite < nRead ? nWrite + N : nWrite) - nRead);
    }
};

struct Registry_14065A480
{
    char pad0x00[0x08];
    Ring_14065A480<0x401> tRing08;              // 0x08
    char pad0x18[0xBA308 - 0x18];
    int nCountBA308;                            // 0xBA308
    char pad0xBA30C[0xBC318 - 0xBA30C];
    Ring_14065A480<0x13> tRingBC318;            // 0xBC318
    char pad0xBC328[0xBFA60 - 0xBC328];
    Ring_14065A480<0x13> tRingBFA60;            // 0xBFA60
    char pad0xBFA70[0xC31A8 - 0xBFA70];
    Ring_14065A480<3> tRingC31A8;               // 0xC31A8
    char pad0xC31B8[0xC3AF0 - 0xC31B8];
    bool bC3AF0;                                // 0xC3AF0
};

static inline Registry_14065A480* GetRegistry_14065A480()
{
    return (Registry_14065A480*)sub_000000014065E330();
}

struct Object_14065A480
{
    char pad0x000[0x200];
    int nState;                                 // 0x200
};

// Returns how many entries wait in the registry queue that matches the object's state.
// 0x000000014065A480
int sub_000000014065A480(Object_14065A480* pObject)
{
    switch (pObject->nState)
    {
    case 0:
        if (GetRegistry_14065A480()->bC3AF0)
            return GetRegistry_14065A480()->tRing08.Count();
        return GetRegistry_14065A480()->nCountBA308;
    case 1:
    {
        const Ring_14065A480<0x13>* pRing;
        if (SpriteMode_14066BB00())
            pRing = &GetRegistry_14065A480()->tRingBC318;
        else
            pRing = &GetRegistry_14065A480()->tRingBFA60;
        return pRing->Count();
    }
    case 2:
        if (!SpriteMode_14066BB00())
            return GetRegistry_14065A480()->tRingC31A8.Count();
        break;
    }
    return 0;
}
