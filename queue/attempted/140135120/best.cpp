// Plays the cursor-click effect at a screen point: with effects on, the shared sprite is drawn centred on the point
// through the player's effect path; otherwise the plain click path runs.
#include <math.h>

struct HWND__;
extern HWND__* g_0000000141E07BB8; // 0x0000000141E07BB8
void sub_0000000140B3BE70(HWND__* hWnd, bool bCustomCursor);   // 0x0000000140B3BE70

struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

// The node's scale times all its ancestors' scales.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

struct UI : sub_0000000140154A50_Node
{
    char aUnknown088[0xB9 - 0x88];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
};
struct SpriteHolder_1405F4570
{
    void* pFirst;
    void* pSecond;

    Size_1405F4570 GetFrameSize(int nDirection) const;   // 0x00000001405F4570
};
extern SpriteHolder_1405F4570* g_0000000141D23628; // 0x0000000141D23628

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_140133D30
{
    unsigned long long nValue;

    static unsigned long long Unscramble(unsigned long long n) { return (n ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull; }
    void* Get() const { return reinterpret_cast<void*>(Unscramble(nValue)); }
};
static ScrambledPtr_140133D30 g_0000000141DEBBA0;   // 0x0000000141DEBBA0

struct Unit;
struct Point_140139450 { int nX; int nY; };
inline Point_140139450 operator-(Point_140139450 a, Point_140139450 b) { Point_140139450 r; r.nX = a.nX - b.nX; r.nY = a.nY - b.nY; return r; }

template <class T>
struct Optional_140139450
{
    T tValue;
    bool bHas;

    Optional_140139450() : bHas(false) {}
    Optional_140139450(const Optional_140139450& tOther) : bHas(tOther.bHas) { if (bHas) tValue = tOther.tValue; }
    ~Optional_140139450() { bHas = false; }
};

void sub_00000001400920B0(Unit* pUnit, SpriteHolder_1405F4570* pSprite, Point_140139450 tPoint, float fScale, Optional_140139450<float> tOptional);   // 0x00000001400920B0
void sub_00000001400CA5E0(Unit* pUnit, int nX, int nY, bool bFlag);   // 0x00000001400CA5E0

inline const Size_1405F4570* Addr_140135120(const Size_1405F4570& t) { return &t; }

// 0x0000000140135120
void sub_0000000140135120(Point_140139450 tPoint)
{
    sub_0000000140B3BE70(g_0000000141E07BB8, false);

    UI* pUI = g_0000000141E076A8;
    bool bEnabled;
    if (pUI)
        bEnabled = pUI->bEnabled;
    else
        bEnabled = g_0000000141DEF328 > 0.0f;

    if (bEnabled)
    {
        if (g_0000000141D23628)
        {
            float fScale;
            if (pUI)
                fScale = GetScale_140154A50(pUI);
            else
                fScale = 1.0f;

            const Size_1405F4570* pSize = Addr_140135120(g_0000000141D23628->GetFrameSize(0));


            sub_00000001400920B0(static_cast<Unit*>(g_0000000141DEBBA0.Get()), g_0000000141D23628, tPoint - Point_140139450{ ((int)roundf((float)pSize->nWidth * 0.5f * fScale)), ((int)roundf((float)pSize->nHeight * 0.5f * fScale)) }, fScale, Optional_140139450<float>());
        }
    }
    else
    {
        sub_00000001400CA5E0(static_cast<Unit*>(g_0000000141DEBBA0.Get()), tPoint.nX, tPoint.nY, true);
    }
}
