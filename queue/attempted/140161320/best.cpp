// Plays the cursor-click effect at a screen point: with effects on, the shared sprite is drawn centred on the point
// through the player's effect path; otherwise the plain click path runs.
#include <math.h>

struct HWND__;
extern HWND__* g_0000000141EF6E20; // 0x0000000141EF6E20
void sub_0000000140BB5D70(HWND__* hWnd, bool bCustomCursor);   // 0x0000000140BB5D70

struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

// The node's scale times all its ancestors' scales.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

struct UI : sub_0000000140189160_Node
{
    char aUnknown088[0xB9 - 0x88];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct Size_140663EB0
{
    int nWidth;
    int nHeight;
    Size_140663EB0() : nWidth(0), nHeight(0) {}
};
struct SpriteHolder_140663EB0
{
    void* pFirst;
    void* pSecond;

    Size_140663EB0 GetFrameSize(int nDirection) const;   // 0x0000000140663EB0
};
extern SpriteHolder_140663EB0* g_0000000141E128A8; // 0x0000000141E128A8

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_14015F290
{
    unsigned long long nValue;

    static unsigned long long Unscramble(unsigned long long n) { return (n ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull; }
    void* Get() const { return reinterpret_cast<void*>(Unscramble(nValue)); }
};
static ScrambledPtr_14015F290 g_00000001419E95B8;   // 0x00000001419E95B8

struct Unit;
struct Point_140167930 { int nX; int nY; };
inline Point_140167930 operator-(Point_140167930 a, Point_140167930 b) { Point_140167930 r; r.nX = a.nX - b.nX; r.nY = a.nY - b.nY; return r; }

template <class T>
struct Optional_140167930
{
    T tValue;
    bool bHas;

    Optional_140167930() : bHas(false) {}
    Optional_140167930(const Optional_140167930& tOther) : bHas(tOther.bHas) { if (bHas) tValue = tOther.tValue; }
    ~Optional_140167930() { bHas = false; }
};

void sub_00000001400A29A0(Unit* pUnit, SpriteHolder_140663EB0* pSprite, Point_140167930 tPoint, float fScale, Optional_140167930<float> tOptional);   // 0x00000001400A29A0
void sub_00000001400E1C20(Unit* pUnit, int nX, int nY, bool bFlag);   // 0x00000001400E1C20

inline const Size_140663EB0* Addr_140161320(const Size_140663EB0& t) { return &t; }

// 0x0000000140161320
void sub_0000000140161320(Point_140167930 tPoint)
{
    sub_0000000140BB5D70(g_0000000141EF6E20, false);

    UI* pUI = g_0000000141EF6910;
    bool bEnabled;
    if (pUI)
        bEnabled = pUI->bEnabled;
    else
        bEnabled = g_0000000141EDE590 > 0.0f;

    if (bEnabled)
    {
        if (g_0000000141E128A8)
        {
            float fScale;
            if (pUI)
                fScale = GetScale_140189160(pUI);
            else
                fScale = 1.0f;

            const Size_140663EB0* pSize = Addr_140161320(g_0000000141E128A8->GetFrameSize(0));


            sub_00000001400A29A0(static_cast<Unit*>(g_00000001419E95B8.Get()), g_0000000141E128A8, tPoint - Point_140167930{ ((int)roundf((float)pSize->nWidth * 0.5f * fScale)), ((int)roundf((float)pSize->nHeight * 0.5f * fScale)) }, fScale, Optional_140167930<float>());
        }
    }
    else
    {
        sub_00000001400E1C20(static_cast<Unit*>(g_00000001419E95B8.Get()), tPoint.nX, tPoint.nY, true);
    }
}
