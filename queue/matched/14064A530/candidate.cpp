class Heap_14064A530
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141658890[];   // 0x0000000141658890

struct Base_14064A530
{
    void* pVtbl;                            // 0x000
    char unk0x008[0x88 - 0x08];

    Base_14064A530(void* pFirst, void* pSecond);   // 0x00000001405F75A0
};
struct Control_14064A530
{
    char aData[0x230];

    Control_14064A530(const char* szName, void* pOwner);   // 0x00000001401E1A40
};
// The middle class: a scale and a cleared field.
struct Scaled_14064A530 : Base_14064A530
{
    float fScale;                           // 0x088
    int n8C;                                // 0x08C

    __forceinline Scaled_14064A530(void* pFirst, void* pSecond)
        : Base_14064A530(pFirst, pSecond), fScale(1.0f), n8C(0)
    {
        pVtbl = g_0000000141658890;
    }
};

struct Object_14064A530 : Scaled_14064A530
{
    Control_14064A530 tControl;             // 0x090
    bool bSet;                              // 0x2C0
    void* pBegin;                           // 0x2C8
    void* pEnd;                             // 0x2D0
    void* pCapacity;                        // 0x2D8
    bool bOn;                               // 0x2E0

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_14064A530*)((char*)&g_0000000141998D18))->Alloc(nSize, 4);
    }

    __forceinline Object_14064A530(void* pFirst, void* pSecond)
        : Scaled_14064A530(pFirst, pSecond), tControl("Text", this), bSet(false), pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr), bOn(true)
    {
    }
};

// Makes the object from the game heap: its base with the two arguments, then the control and an empty list.
// 0x000000014064A530
Object_14064A530* sub_000000014064A530(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_14064A530(pFirst, pSecond);
}
