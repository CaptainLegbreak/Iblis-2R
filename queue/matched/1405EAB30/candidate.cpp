struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}

void* sub_00000001405EE970();   // 0x00000001405EE970

template <int N>
struct Ring_1405EAB30
{
    unsigned long long nRead;           // 0x00
    unsigned long long nWrite;          // 0x08

    int Count() const
    {
        return (int)((nWrite < nRead ? nWrite + N : nWrite) - nRead);
    }
};

struct Registry_1405EAB30
{
    char pad0x00[0x08];
    Ring_1405EAB30<0x401> tRing08;              // 0x08
    char pad0x18[0xBA308 - 0x18];
    int nCountBA308;                            // 0xBA308
    char pad0xBA30C[0xBC318 - 0xBA30C];
    Ring_1405EAB30<0x13> tRingBC318;            // 0xBC318
    char pad0xBC328[0xBFA60 - 0xBC328];
    Ring_1405EAB30<0x13> tRingBFA60;            // 0xBFA60
    char pad0xBFA70[0xC31A8 - 0xBFA70];
    Ring_1405EAB30<3> tRingC31A8;               // 0xC31A8
    char pad0xC31B8[0xC3AF0 - 0xC31B8];
    bool bC3AF0;                                // 0xC3AF0
};

static inline Registry_1405EAB30* GetRegistry_1405EAB30()
{
    return (Registry_1405EAB30*)sub_00000001405EE970();
}

struct Object_1405EAB30
{
    char pad0x000[0x200];
    int nState;                                 // 0x200
};

// Returns how many entries wait in the registry queue that matches the object's state.
// 0x00000001405EAB30
int sub_00000001405EAB30(Object_1405EAB30* pObject)
{
    switch (pObject->nState)
    {
    case 0:
        if (GetRegistry_1405EAB30()->bC3AF0)
            return GetRegistry_1405EAB30()->tRing08.Count();
        return GetRegistry_1405EAB30()->nCountBA308;
    case 1:
    {
        const Ring_1405EAB30<0x13>* pRing;
        if (SpriteMode_1405FC1C0())
            pRing = &GetRegistry_1405EAB30()->tRingBC318;
        else
            pRing = &GetRegistry_1405EAB30()->tRingBFA60;
        return pRing->Count();
    }
    case 2:
        if (!SpriteMode_1405FC1C0())
            return GetRegistry_1405EAB30()->tRingC31A8.Count();
        break;
    }
    return 0;
}
