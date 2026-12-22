extern "C" float roundf(float fValue);
struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The node's own scale times those of its parents.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

struct Context_140544FD0
{
    char unk0x00[0x20];
    void* pView;                            // 0x20
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
struct PointF_14009D360
{
    float x;
    float y;
};
bool sub_00000001405696C0(void* pView, void* pUnit, PointF_14009D360* pOut, bool bFlag);   // 0x00000001405696C0

struct Scale_14009D360
{
    float fValue;
};

inline float GetScale_14009D360(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

// The unit's place on the screen, moved by a scaled offset, as two ints in one value (x low, y high); all bits set when it isn't shown.
// 0x000000014009D360
unsigned long long sub_000000014009D360(void* pUnit, PointF_14009D360 tOffset)
{
    void* pView = sub_0000000140544FD0()->pView;
    PointF_14009D360 tPlace;
    if (pView && sub_00000001405696C0(pView, pUnit, &tPlace, true))
    {
        const Scale_14009D360 tScale = { GetScale_14009D360(g_0000000141EF6910) };
        return (unsigned long long)(unsigned int)(int)roundf(tScale.fValue * tOffset.y + tPlace.y) << 32
            | (unsigned int)(int)roundf(tScale.fValue * tOffset.x + tPlace.x);
    }
    return ~0ull;
}
