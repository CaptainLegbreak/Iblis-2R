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
struct SpriteHolder_14066BB00 {FirstSprite_14066BB00* pFirst;SecondSprite_14066BB00* pSecond;
 bool IsPresent()const {if(SpriteMode_14066BB00())return pFirst!=nullptr;return pSecond!=nullptr;}
 void GetDimensions(int& width,int& height)const {
  if(SpriteMode_14066BB00()) {if(pFirst){width=pFirst->nWidth;height=pFirst->nHeight;}}
  else if(pSecond) {unsigned int index=FirstBitOrdinal_14066BB00(pSecond->nMask);
   int frame=g_00000001416B2480[index].nCount*pSecond->nFrame;
   unsigned int offset=pSecond->aOffsets[frame];const Frame_14066BB00* p=(const Frame_14066BB00*)((const char*)pSecond+offset);width=p->nWidth;height=p->nHeight;}
 }
};
struct sub_000000014066C040_Panel {char padding[0x78];int nWidth,nHeight;char gap80[8];SpriteHolder_14066BB00* pSprite;};
// Updates cached dimensions only when the selected sprite representation is present.
// 0x000000014066BB00
void sub_000000014066BB00(sub_000000014066C040_Panel* p) {if(p->pSprite && p->pSprite->IsPresent()){int width=0,height=0;p->pSprite->GetDimensions(width,height);p->nWidth=width;p->nHeight=height;}}
