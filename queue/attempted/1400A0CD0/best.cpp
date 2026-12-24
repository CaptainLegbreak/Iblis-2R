// Sets up the automap's sprites: initialises the four layers and works out each one's scale against its reference
// size (the first one's is kept), loads the AUTOMAP/Units sprite and keeps the size of its first frame.
#include <intrin.h>

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct Direction_1405FC1C0 {int nCount;char padding[252];};
extern const Direction_1405FC1C0 g_00000001415CBD10[]; // 0x00000001415CBD10
struct FirstSprite_1405FC1C0 {char padding[0xC0];int nHeight;char gapC4[12];int nWidth;};
struct SecondSprite_1405FC1C0 {char padding[0x10];unsigned int nMask;int nFrame;unsigned int aOffsets[1];};
struct Frame_1405FC1C0 {unsigned int unknown;int nWidth,nHeight;};
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}
// non-original: names the observed guarded first-set-bit ordinal operation.
inline unsigned int FirstBitOrdinal_1405FC1C0(unsigned int mask) {if(mask){unsigned long index;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int w, int h) : nWidth(w), nHeight(h) {}
};

struct SpriteHolder_1400A0CD0
{
    FirstSprite_1405FC1C0* pFirst;
    SecondSprite_1405FC1C0* pSecond;

    // the verified 0x1405F4570 for direction 0, inlined here
    Size_1405F4570 GetFirstFrameSize() const
    {
        Size_1405F4570 tSize;
        if (SpriteMode_1405FC1C0())
        {
            if (pFirst)
                tSize = Size_1405F4570(pFirst->nWidth, pFirst->nHeight);
        }
        else if (pSecond)
        {
            unsigned int index = FirstBitOrdinal_1405FC1C0(pSecond->nMask);
            int frame = g_00000001415CBD10[index].nCount * pSecond->nFrame;
            unsigned int offset = pSecond->aOffsets[frame];
            const Frame_1405FC1C0* p = (const Frame_1405FC1C0*)((const char*)pSecond + offset);
            tSize = Size_1405F4570(p->nWidth, p->nHeight);
        }
        return tSize;
    }
};

struct IntPair_1400A0CD0
{
    int x, y;
};

struct Layer_1400A0CD0
{
    char unk00[0x50];
    IntPair_1400A0CD0 tSize;                // 0x50
};

struct Vec2_1400A0CD0
{
    float x, y;

    Vec2_1400A0CD0() {}
    Vec2_1400A0CD0(float fx, float fy) : x(fx), y(fy) {}
    template <class T> explicit Vec2_1400A0CD0(const T& t) : x((float)t.x), y((float)t.y) {}
    Vec2_1400A0CD0 operator/(const Vec2_1400A0CD0& o) const { return Vec2_1400A0CD0(x / o.x, y / o.y); }
};

extern char g_0000000141D22920[352];   // 0x0000000141D22920
extern const IntPair_1400A0CD0 g_00000001415695B0[4];   // 0x00000001415695B0
extern Vec2_1400A0CD0 g_0000000141DE1180;   // 0x0000000141DE1180
extern SpriteHolder_1400A0CD0 g_0000000141D22910;   // 0x0000000141D22910
extern Size_1405F4570 g_0000000141DE1170;   // 0x0000000141DE1170

void sub_00000001400A0E50(Layer_1400A0CD0* pLayer);   // 0x00000001400A0E50
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0

// 0x00000001400A0CD0
void sub_00000001400A0CD0()
{
    Layer_1400A0CD0* aLayers = (Layer_1400A0CD0*)g_0000000141D22920;
    for (int i = 0; i < 4; ++i)
    {
        sub_00000001400A0E50(&aLayers[i]);
        Vec2_1400A0CD0 tScale;
        const IntPair_1400A0CD0& tRef = g_00000001415695B0[i];
        const IntPair_1400A0CD0& tSize = aLayers[i].tSize;
        tScale.x = (float)tSize.x / (float)tRef.x;
        tScale.y = (float)tSize.y / (float)tRef.y;
        if (i == 0)
            *(double*)&g_0000000141DE1180 = *(double*)&tScale;
    }
    sub_00000001405F42B0(&g_0000000141D22910, (void*)"AUTOMAP/Units", nullptr);
    g_0000000141DE1170 = g_0000000141D22910.GetFirstFrameSize();
}
