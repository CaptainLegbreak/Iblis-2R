#include <new>
#include <math.h>
struct RenderDevice_1408DA4E0;
struct RenderVtbl_1408DA4E0 {
 void* pad000[22];void (*BindB0)(RenderDevice_1408DA4E0*,int,void*,unsigned int,int);
 void* pad0B8[50];void (*Bind248)(RenderDevice_1408DA4E0*,int,void*,unsigned int,int);
 void* pad250[13];void (*SetFloat)(RenderDevice_1408DA4E0*,const float*);void (*SetRect)(RenderDevice_1408DA4E0*,const int*);
};
struct RenderDevice_1408DA4E0 {RenderVtbl_1408DA4E0* pVtbl;};
struct DeviceOwner_1408DA4E0 {char pad00[0x20];RenderDevice_1408DA4E0 tDevice;};
struct Renderer_1408DA4E0 {void* unknown0;DeviceOwner_1408DA4E0* pOwner;};
struct View_1408DA4E0 {char pad00[0x10];float nWidth,nHeight;char pad18[8];float nX,nY;};
struct Image_1408DA4E0 {void* pTexture;View_1408DA4E0* pView;unsigned int nValue;};
struct Viewport_1408DA4E0 { float x,y,w,h,minZ,maxZ; Viewport_1408DA4E0(float Y,float X,float H,float W):x(X),y(Y),w(W),h(H),minZ(0),maxZ(1) {} };
// non-original: factored scissor helper preserves the observed rounding and output semantics.
inline void SetScissor_1408DA4E0(Renderer_1408DA4E0* pThis,View_1408DA4E0* v) {
 int rect[4];
 float x=v->nX,y=v->nY;
 int left=(int)roundf(x),top=(int)roundf(y),right=(int)roundf(x+v->nWidth),bottom=(int)roundf(y+v->nHeight);
 rect[0]=left;rect[1]=top;rect[2]=right-left;rect[3]=bottom-top;
 RenderDevice_1408DA4E0* d=&pThis->pOwner->tDevice;d->pVtbl->SetRect(d,rect);
}
// Binds the image resources and sets float viewport plus a rounded integer scissor rectangle.
// 0x00000001408DA4E0
void sub_00000001408DA4E0(Renderer_1408DA4E0* pThis,Image_1408DA4E0* pImage) {
 RenderDevice_1408DA4E0* d=&pThis->pOwner->tDevice;
 d->pVtbl->Bind248(d,8,pImage->pTexture,pImage->nValue,0x260);
 d=&pThis->pOwner->tDevice;d->pVtbl->Bind248(d,0x16,pImage->pTexture,pImage->nValue,0x260);
 d=&pThis->pOwner->tDevice;d->pVtbl->BindB0(d,0x10,pImage->pTexture,pImage->nValue,0x260);
 {
 union Buffer_1408DA4E0 {Viewport_1408DA4E0 viewport;int rect[4];Buffer_1408DA4E0(){}~Buffer_1408DA4E0(){}} b;
 View_1408DA4E0* v=pImage->pView;
 new(&b.viewport) Viewport_1408DA4E0(v->nY,v->nX,v->nHeight,v->nWidth);
 d=&pThis->pOwner->tDevice;d->pVtbl->SetFloat(d,&b.viewport.x);
 }
 SetScissor_1408DA4E0(pThis,pImage->pView);
}
