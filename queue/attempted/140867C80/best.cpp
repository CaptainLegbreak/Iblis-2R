#include <xmmintrin.h>
struct Vec2_140928F50
{
    float x;
    float y;
};

extern const float g_000000014157B538[2];   // 0x000000014157B538
extern const Vec2_140928F50 g_0000000141C24110[2];   // 0x0000000141C24110
extern const Vec2_140928F50 g_0000000141C24120[32];   // 0x0000000141C24120

// 0x0000000140928F50
static __declspec(noinline) Vec2_140928F50 sub_0000000140928F50(int nKind, unsigned int nIndex)
{
    Vec2_140928F50 tResult = {};
    if (nKind == 1)
        tResult.x = g_000000014157B538[nIndex & 1];
    else if (nKind == 2)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24110[nIndex & 1];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    else if (nKind == 3)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24120[nIndex & 0x1f];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    return tResult;
}
struct Matrix_140867C80{float m[16];};struct Vec4_140867C80{float x,y,z,w;};
Matrix_140867C80*sub_0000000140B51B50(Matrix_140867C80*,const Vec4_140867C80*,const Vec4_140867C80*,const Vec4_140867C80*); // 0x140B51B50
extern const float g_0000000141735A60; // 0x141735A60
extern const __m128 g_0000000141575290; // 0x141575290
extern const __m128 g_00000001415752D0; // 0x1415752D0
struct Dimensions_140867C80{char pad[16];float width,height;};struct RenderLink_140867C80{void*pad;Dimensions_140867C80*dimensions;};struct Render_140867C80{char gap[0x1267f8];RenderLink_140867C80*link;int frame;};
// non-original: inferred render-jitter transform interfaces; independently verified sample generator retained in full.
// 0x140867C80
Matrix_140867C80*sub_0000000140867C80(Render_140867C80*r,Matrix_140867C80*out,int kind){auto sample=sub_0000000140928F50(kind,(r->frame-1)&31);__m128 packedOffset=_mm_set_ps(0,0,sample.y,sample.x);auto&offset=*(Vec4_140867C80*)&packedOffset;auto dims=r->link->dimensions;offset.x=offset.x*g_0000000141735A60/dims->width;offset.y=offset.y*g_0000000141735A60/dims->height;__m128 a=g_0000000141575290,b=g_00000001415752D0;sub_0000000140B51B50(out,&offset,(const Vec4_140867C80*)&b,(const Vec4_140867C80*)&a);return out;}


