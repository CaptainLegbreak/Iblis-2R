// Sets up the automap's sprites: initialises the four layers and works out each one's scale against its reference
// size (the first one's is kept), loads the AUTOMAP/Units sprite and keeps the size of its first frame.
#include <intrin.h>

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct Direction_14066BB00 {int nCount;char padding[252];};
extern const Direction_14066BB00 g_00000001416B2480[]; // 0x00000001416B2480
struct FirstSprite_14066BB00 {char padding[0xC0];int nHeight;char gapC4[12];int nWidth;};
struct SecondSprite_14066BB00 {char padding[0x10];unsigned int nMask;int nFrame;unsigned int aOffsets[1];};
struct Frame_14066BB00 {unsigned int unknown;int nWidth,nHeight;};
inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}
// non-original: names the observed guarded first-set-bit ordinal operation.
inline unsigned int FirstBitOrdinal_14066BB00(unsigned int mask) {if(mask){unsigned long index;_BitScanForward(&index,mask);return index+1;}return 0;}

struct Size_140663EB0
{
    int nWidth;
    int nHeight;
    Size_140663EB0() : nWidth(0), nHeight(0) {}
    Size_140663EB0(int w, int h) : nWidth(w), nHeight(h) {}
};

struct SpriteHolder_1400B1C20
{
    FirstSprite_14066BB00* pFirst;
    SecondSprite_14066BB00* pSecond;

    // the verified 0x140663EB0 for direction 0, inlined here
    Size_140663EB0 GetFirstFrameSize() const
    {
        Size_140663EB0 tSize;
        if (SpriteMode_14066BB00())
        {
            if (pFirst)
                tSize = Size_140663EB0(pFirst->nWidth, pFirst->nHeight);
        }
        else if (pSecond)
        {
            unsigned int index = FirstBitOrdinal_14066BB00(pSecond->nMask);
            int frame = g_00000001416B2480[index].nCount * pSecond->nFrame;
            unsigned int offset = pSecond->aOffsets[frame];
            const Frame_14066BB00* p = (const Frame_14066BB00*)((const char*)pSecond + offset);
            tSize = Size_140663EB0(p->nWidth, p->nHeight);
        }
        return tSize;
    }
};

struct IntPair_1400B1C20
{
    int x, y;
};

struct Layer_1400B1C20
{
    char unk00[0x50];
    IntPair_1400B1C20 tSize;                // 0x50
};

struct Vec2_1400B1C20
{
    float x, y;

    Vec2_1400B1C20() {}
    Vec2_1400B1C20(float fx, float fy) : x(fx), y(fy) {}
    template <class T> explicit Vec2_1400B1C20(const T& t) : x((float)t.x), y((float)t.y) {}
    Vec2_1400B1C20 operator/(const Vec2_1400B1C20& o) const { return Vec2_1400B1C20(x / o.x, y / o.y); }
};

extern char g_0000000141E11B60[352];   // 0x0000000141E11B60
extern const IntPair_1400B1C20 g_0000000141605428[4];   // 0x0000000141605428
extern Vec2_1400B1C20 g_0000000141ED0458;   // 0x0000000141ED0458
extern SpriteHolder_1400B1C20 g_0000000141E11B50;   // 0x0000000141E11B50
extern Size_140663EB0 g_0000000141ECE448;   // 0x0000000141ECE448

void sub_00000001400B1DA0(Layer_1400B1C20* pLayer);   // 0x00000001400B1DA0
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0

// 0x00000001400B1C20
void sub_00000001400B1C20()
{
    Layer_1400B1C20* aLayers = (Layer_1400B1C20*)g_0000000141E11B60;
    for (int i = 0; i < 4; ++i)
    {
        sub_00000001400B1DA0(&aLayers[i]);
        Vec2_1400B1C20 tScale;
        const IntPair_1400B1C20& tRef = g_0000000141605428[i];
        const IntPair_1400B1C20& tSize = aLayers[i].tSize;
        tScale.x = (float)tSize.x / (float)tRef.x;
        tScale.y = (float)tSize.y / (float)tRef.y;
        if (i == 0)
            *(double*)&g_0000000141ED0458 = *(double*)&tScale;
    }
    sub_0000000140663BF0(&g_0000000141E11B50, (void*)"AUTOMAP/Units", nullptr);
    g_0000000141ECE448 = g_0000000141E11B50.GetFirstFrameSize();
}
