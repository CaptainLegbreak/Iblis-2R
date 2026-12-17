// non-original: local SSE declarations because the pinned compiler bundle has no SDK headers.
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_loadu_ps(const float*);
extern "C" void _mm_storeu_ps(float*,__m128);
#pragma intrinsic(_mm_loadu_ps,_mm_storeu_ps)
struct Vec4_14066E0F0 { unsigned int x,y,z,w; };
struct Widget_14066E0F0 {
    char pad000[0x579]; bool bSelected; char pad57A[0x96]; int nCurrent; int nValue614; char pad618[4];
    Vec4_14066E0F0 tCurrent; char pad62C[0xBC]; int nNormal; int nSelected; char pad6F0[4]; int nPrevious;
    char pad6F8[0x10]; Vec4_14066E0F0 tNext; char pad718[0x70]; unsigned int nX,nY; char pad790[0x1B8];
    unsigned int nOffsetX,nOffsetY,nBaseX,nBaseY; char pad958[0x68]; unsigned int nOriginX,nOriginY;
};
struct PanelGroup { char pad000[0x178]; Widget_14066E0F0* pActive; };
struct UI { char _unk0x00[0xB8]; bool pending; bool bEnabled; char _unk0xBA[0x16]; PanelGroup* group; bool bD8,bD9,bDirty; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// non-original: volatile state stores retain field-update ordering; explicit shared geometry labels retain the two inlined state-setter paths.
// 0x000000014066E0F0
void sub_000000014066E0F0(Widget_14066E0F0* pThis) {
    if(pThis->nCurrent==pThis->nPrevious) {
        unsigned int nX,nY;
        if(pThis->bSelected && g_0000000141EF6910->group->pActive==pThis) {
            *(volatile int*)&pThis->nCurrent=pThis->nSelected;
            nX=*(volatile unsigned int*)&pThis->nOriginX; nY=*(volatile unsigned int*)&pThis->nOriginY;
            goto selected;
        } else {
            const int nState=pThis->nNormal;
            *(volatile int*)&pThis->nCurrent=nState;
            nX=*(volatile unsigned int*)&pThis->nOriginX; nY=*(volatile unsigned int*)&pThis->nOriginY;
            if(nState==pThis->nSelected) goto selected;
            goto normal;
        }
selected:
        {
            const unsigned int nBaseX=pThis->nBaseX+pThis->nOffsetX;
            const unsigned int nBaseY=pThis->nBaseY+pThis->nOffsetY;
            pThis->nX=nBaseX+nX;
            pThis->nY=nBaseY+nY;
        }
        goto done;
normal:
        pThis->nX=nX+pThis->nBaseX;
        pThis->nY=pThis->nBaseY+nY;
    }
done:
    _mm_storeu_ps((float*)&pThis->tCurrent,_mm_loadu_ps((float*)&pThis->tNext));
    pThis->nValue614=(int)pThis->tNext.w;
}


