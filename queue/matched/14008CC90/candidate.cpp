extern "C" float roundf(float fValue);
struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The node's own scale times those of its parents.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

struct Context_1404D6780
{
    char unk0x00[0x20];
    void* pView;                            // 0x20
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct PointF_14008CC90
{
    float x;
    float y;
};
bool sub_00000001404FACB0(void* pView, void* pUnit, PointF_14008CC90* pOut, bool bFlag);   // 0x00000001404FACB0

struct Scale_14008CC90
{
    float fValue;
};

inline float GetScale_14008CC90(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

// The unit's place on the screen, moved by a scaled offset, as two ints in one value (x low, y high); all bits set when it isn't shown.
// 0x000000014008CC90
unsigned long long sub_000000014008CC90(void* pUnit, PointF_14008CC90 tOffset)
{
    void* pView = sub_00000001404D6780()->pView;
    PointF_14008CC90 tPlace;
    if (pView && sub_00000001404FACB0(pView, pUnit, &tPlace, true))
    {
        const Scale_14008CC90 tScale = { GetScale_14008CC90(g_0000000141E076A8) };
        return (unsigned long long)(unsigned int)(int)roundf(tScale.fValue * tOffset.y + tPlace.y) << 32
            | (unsigned int)(int)roundf(tScale.fValue * tOffset.x + tPlace.x);
    }
    return ~0ull;
}
