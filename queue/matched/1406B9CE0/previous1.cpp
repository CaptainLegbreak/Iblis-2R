class Heap_1406B9CE0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141745468[];   // 0x0000000141745468
extern const char g_000000014173EB8C[];   // 0x000000014173EB8C

struct Base_1406B9CE0
{
    void* pVtbl;                            // 0x000
    char unk0x008[0x88 - 0x08];

    Base_1406B9CE0(void* pFirst, void* pSecond);   // 0x0000000140666EE0
};
struct Control_1406B9CE0
{
    char aData[0x230];

    Control_1406B9CE0(const char* szName, void* pOwner);   // 0x00000001402256E0
};
// The middle class: a scale and a cleared field.
struct Scaled_1406B9CE0 : Base_1406B9CE0
{
    float fScale;                           // 0x088
    int n8C;                                // 0x08C

    __forceinline Scaled_1406B9CE0(void* pFirst, void* pSecond)
        : Base_1406B9CE0(pFirst, pSecond), fScale(1.0f), n8C(0)
    {
        pVtbl = g_0000000141745468;
    }
};

struct Object_1406B9CE0 : Scaled_1406B9CE0
{
    Control_1406B9CE0 tControl;             // 0x090
    bool bSet;                              // 0x2C0
    void* pBegin;                           // 0x2C8
    void* pEnd;                             // 0x2D0
    void* pCapacity;                        // 0x2D8
    bool bOn;                               // 0x2E0

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_1406B9CE0*)g_0000000141A87F18)->Alloc(nSize, 4);
    }

    __forceinline Object_1406B9CE0(void* pFirst, void* pSecond)
        : Scaled_1406B9CE0(pFirst, pSecond), tControl(g_000000014173EB8C, this), bSet(false), pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr), bOn(true)
    {
    }
};

// Makes the object from the game heap: its base with the two arguments, then the control and an empty list.
// 0x00000001406B9CE0
Object_1406B9CE0* sub_00000001406B9CE0(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_1406B9CE0(pFirst, pSecond);
}
