#include <xmmintrin.h>
struct Vec2_14099BB90
{
    float x;
    float y;
};

extern const float g_000000014165CEE8[2];   // 0x000000014165CEE8
extern const Vec2_14099BB90 g_0000000141D132E0[2];   // 0x0000000141D132E0
extern const Vec2_14099BB90 g_0000000141D132F0[32];   // 0x0000000141D132F0

// 0x000000014099BB90
static __declspec(noinline) Vec2_14099BB90 sub_000000014099BB90(int nKind, unsigned int nIndex)
{
    Vec2_14099BB90 tResult = {};
    if (nKind == 1)
        tResult.x = g_000000014165CEE8[nIndex & 1];
    else if (nKind == 2)
    {
        const Vec2_14099BB90& tEntry = g_0000000141D132E0[nIndex & 1];
        Vec2_14099BB90 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    else if (nKind == 3)
    {
        const Vec2_14099BB90& tEntry = g_0000000141D132F0[nIndex & 0x1f];
        Vec2_14099BB90 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    return tResult;
}
struct Matrix_1408D9180{float m[16];};struct Vec4_1408D9180{float x,y,z,w;};
Matrix_1408D9180*sub_0000000140BCBEF0(Matrix_1408D9180*,const Vec4_1408D9180*,const Vec4_1408D9180*,const Vec4_1408D9180*); // 0x140BCBEF0
extern const float g_0000000141822720; // 0x141822720
extern const __m128 g_0000000141651030; // 0x141651030
extern const __m128 g_0000000141651070; // 0x141651070
struct Dimensions_1408D9180{char pad[16];float width,height;};struct RenderLink_1408D9180{void*pad;Dimensions_1408D9180*dimensions;};struct Render_1408D9180{char gap[0x1267f8];RenderLink_1408D9180*link;int frame;};
// non-original: inferred render-jitter transform interfaces; independently verified sample generator retained in full.
// 0x1408D9180
Matrix_1408D9180*sub_00000001408D9180(Render_1408D9180*r,Matrix_1408D9180*out,int kind){auto sample=sub_000000014099BB90(kind,(r->frame-1)&31);__m128 packedOffset=_mm_set_ps(0,0,sample.y,sample.x);auto&offset=*(Vec4_1408D9180*)&packedOffset;auto dims=r->link->dimensions;offset.x=offset.x*g_0000000141822720/dims->width;offset.y=offset.y*g_0000000141822720/dims->height;__m128 a=g_0000000141651030,b=g_0000000141651070;sub_0000000140BCBEF0(out,&offset,(const Vec4_1408D9180*)&b,(const Vec4_1408D9180*)&a);return out;}


