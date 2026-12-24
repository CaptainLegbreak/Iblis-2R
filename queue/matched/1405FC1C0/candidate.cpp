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
struct SpriteHolder_1405FC1C0 {FirstSprite_1405FC1C0* pFirst;SecondSprite_1405FC1C0* pSecond;
 bool IsPresent()const {if(SpriteMode_1405FC1C0())return pFirst!=nullptr;return pSecond!=nullptr;}
 void GetDimensions(int& width,int& height)const {
  if(SpriteMode_1405FC1C0()) {if(pFirst){width=pFirst->nWidth;height=pFirst->nHeight;}}
  else if(pSecond) {unsigned int index=FirstBitOrdinal_1405FC1C0(pSecond->nMask);
   int frame=g_00000001415CBD10[index].nCount*pSecond->nFrame;
   unsigned int offset=pSecond->aOffsets[frame];const Frame_1405FC1C0* p=(const Frame_1405FC1C0*)((const char*)pSecond+offset);width=p->nWidth;height=p->nHeight;}
 }
};
struct sub_00000001405FC700_Panel {char padding[0x78];int nWidth,nHeight;char gap80[8];SpriteHolder_1405FC1C0* pSprite;};
// Updates cached dimensions only when the selected sprite representation is present.
// 0x00000001405FC1C0
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* p) {if(p->pSprite && p->pSprite->IsPresent()){int width=0,height=0;p->pSprite->GetDimensions(width,height);p->nWidth=width;p->nHeight=height;}}
