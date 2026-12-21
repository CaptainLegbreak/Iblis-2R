
## 2r-lanes0406-esk (esk), 2026-12-16 17:39:33

Original-image compatibility provenance: guarded runner authenticates documented 95032 original dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, excluding 105 recovered pages and residual missing-code ranges. Compiler pins and setup self-test EQUAL confirmed by coordinator.


Grounded widget current-state update, normal/selected geometry selection, and 16-byte pending rectangle copy. Signed/unsigned coordinate arithmetic produces identical code. Straight-line body189B; separate state-setter helper254B; Point aggregate/custom assignment variants208-263B. Explicit geometry labels permit sharing selected and normal tails, around216-223B versus target217. Volatile state *declaration* reverses the initial compare load order (worse). Labelled volatile accesses through casts can constrain loads/stores, but remain non-original. Last216B source has originX inECX and Y inR9; target wants originX EDX and baseY ECX, also normal state inECX rather thanEAX. Our shared Y expression emits LEA EAX,[RDX+R9] instead of ADD ECX,R9D and then store. Prefix state stores/origin reads can be duplicated as target through explicit selected/normal labels; compiler otherwise sinks common state store. Need different inlining/lifetime or source representation for register choices.

Plain 16-byte struct assignment schedules scalar final-field load/store before SIMD store; SSE intrinsic copy fixes that tail. Pinned compiler has no xmmintrin.h, so a local official-layout __m128 declaration and intrinsic prototypes suffice; this compiles and emits expected MOVUPS copy. Any retained non-original use is labelled. Tried natural nested SetWidgetState/SetPosition helpers, by-value and by-reference Point operators (value introduces64bit pack/spill), custom Point assignment, signedness, explicit common Y tail, volatile state/origin/geometry accesses, and assignment/compound/commuted Y-expression spellings. No exact result.

Near-size source (216B; tool's best.cpp instead preserves the lowest numeric mismatch receipt):

```cpp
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
// non-original: volatile field accesses retain observed update/load ordering; explicit shared geometry labels retain the two inlined state-setter paths.
// 0x000000014066E0F0
void sub_000000014066E0F0(Widget_14066E0F0* pThis) {
    if(pThis->nCurrent==pThis->nPrevious) {
        unsigned int nX,nY,nTempY;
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
            unsigned int nBaseX=pThis->nBaseX;
            nTempY=pThis->nBaseY;
            nBaseX+=pThis->nOffsetX;
            nTempY+=pThis->nOffsetY;
            *(volatile unsigned int*)&pThis->nX=nBaseX+nX;
        }
        goto storeY;
normal:
        nX+=pThis->nBaseX;
        nTempY=pThis->nBaseY;
        pThis->nX=nX;
storeY:
        pThis->nY=nTempY+nY;
    }

done:
    _mm_storeu_ps((float*)&pThis->tCurrent,_mm_loadu_ps((float*)&pThis->tNext));
    pThis->nValue614=(int)pThis->tNext.w;
}



```

## 2r-7a4c (claude), 2026-12-21 03:33:17Z

## 2r-7a4c (Dec 21)
A plain source (inline SetState(pThis, nState): store nCurrent, read origin, selected = base+offset+origin, else
origin+base; then the 16-byte tNext copy) compiles to 254 B with __forceinline (the plain inline is not inlined on one
path); the earlier volatile/goto source (216 B) stays the closest.
