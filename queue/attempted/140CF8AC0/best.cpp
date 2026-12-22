class Allocator_140CBC330
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const void* const g_00000001417999F0[];   // 0x00000001417999F0

void* sub_00000001401F2220(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2220
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Tail_140CF8AC0
{
    long long n190;                         // 0x190
    void* p198;                             // 0x198
    unsigned char pad1A0[0x1D8 - 0x1A0];
    void* p1D8;                             // 0x1D8
    bool b1E0;                              // 0x1E0
    void* p1E8;                             // 0x1E8

    void Init()
    {
        p198 = 0;
        p1D8 = 0;
        b1E0 = false;
        p1E8 = 0;
        n190 = -1;
    }
};

struct Color_140CF8AC0
{
    float r;
    float g;
    float b;
    float a;
};

struct Vec2_140CF8AC0
{
    float x;
    float y;
};

struct Widget_140CF8AC0
{
    const void* const* pVtable;             // 0x000
    unsigned char pad008[0x158 - 0x8];
    Color_140CF8AC0 tColor;                 // 0x158
    Vec2_140CF8AC0 v168;                    // 0x168
    Vec2_140CF8AC0 v170;                    // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    Vec2_140CF8AC0 v188;                    // 0x188
    Tail_140CF8AC0 tTail;                   // 0x190
    unsigned char pad1F0[0x1F8 - 0x1F0];
};

// Allocates a 0x1F8-byte widget (4-byte aligned), runs the base constructor and sets up the derived part.
// 0x0000000140CF8AC0
void* sub_0000000140CF8AC0(void* pUnused, void* pArg1, void* pArg2)
{
    Widget_140CF8AC0* pWidget = (Widget_140CF8AC0*)reinterpret_cast<Allocator_140CBC330*>(g_0000000141A87F18)->Alloc(0x1F8, 4);
    if (pWidget)
    {
        sub_00000001401F2220(pWidget, pArg1, pArg2);
        pWidget->pVtable = g_00000001417999F0;
        pWidget->p178 = 0;
        pWidget->p180 = 0;
        pWidget->tColor = Color_140CF8AC0{ 1.0f, 1.0f, 0.95f, 0.75f };
        pWidget->v168 = Vec2_140CF8AC0{ 0.3f, 0.0f };
        pWidget->v170 = Vec2_140CF8AC0{ 1.0f, 0.0f };
        pWidget->v188 = Vec2_140CF8AC0{ 1.0f, 0.0f };
        pWidget->tTail.Init();
        return pWidget;
    }
    return nullptr;
}
