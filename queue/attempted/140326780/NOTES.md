
## 2r-lanes0406-esk (esk), 2026-12-16 19:49:11

Original-image compatibility: all operations through guarded runner and original88ea dump, uncovered/recovered pages excluded.

Leaf256 B baseline after grouping virtual-base buffer/state stores through one computed pointer; same length as target. Explicit observed virtual-base-table access models unknown stream hierarchy; Writer1403265B0 fieldnames/offsets copied matched3265B0 destructor. Primary VBpointer constantpropagates first read toglobalVBtable+4, original reloadsthis.VBptr; this is semantically equivalent under current typedlayout but different instructions. Consequent R9/R8/R10 (this/buffer/zero) vs targetR10/R9/R11. Volatile primaryVBpointer + actual C++ctor changesstoreordering/firstrelocs without exact. Rejectedvolatileprobe, clean grouped256 B retained. Need true custom stream inheritance/constructor shape, no unknown callee. Fullsource included because nonnumeric relocation failure may prevent best.cpp handoff.

```cpp
struct Writer1403265B0 {const void* pVTable;void* p08;void* p10;void* p18;char* pStart;char* pCursor;void* p30;char* pBuffer;unsigned long long nLength;long long nCapacity;char aBuffer[16];int nMode;};
struct VirtualBase_140326780 {const void* pVTable;Writer1403265B0* pBuffer;int nState;};
struct Stream_140326780 {const int* pVB0;void* p08;const int* pVB10;Writer1403265B0 tBuffer;VirtualBase_140326780 tBase;};
extern const int g_0000000141732178[]; // 0x0000000141732178
extern const int g_0000000141732028[]; // 0x0000000141732028
extern const char g_0000000141732030[]; // 0x0000000141732030
extern const char g_00000001417320E0[]; // 0x00000001417320E0
extern const char g_0000000141732110[]; // 0x0000000141732110
extern const char g_00000001417320B8[]; // 0x00000001417320B8
extern const char g_00000001417320E8[]; // 0x00000001417320E8
extern const char g_0000000141732118[]; // 0x0000000141732118
// non-original: explicit virtual-base-table displacement access spells the observed inlined stream constructors.
inline VirtualBase_140326780* Base0_140326780(Stream_140326780* p){return (VirtualBase_140326780*)((char*)p+p->pVB0[1]);}
inline VirtualBase_140326780* Base10_140326780(Stream_140326780* p){return (VirtualBase_140326780*)((char*)p+16+p->pVB10[1]);}
// 0x0000000140326780
Stream_140326780* sub_0000000140326780(Stream_140326780* p) {
 Writer1403265B0* b=&p->tBuffer;
 p->pVB0=g_0000000141732178;p->tBase.pBuffer=nullptr;p->pVB10=g_0000000141732028;p->tBase.nState=0;p->tBase.pVTable=g_00000001417320E0;
 Base0_140326780(p)->pVTable=g_0000000141732030;p->p08=nullptr;
 VirtualBase_140326780* v0=Base0_140326780(p);v0->pBuffer=b;v0->nState=b==nullptr;
 Base10_140326780(p)->pVTable=g_0000000141732110;VirtualBase_140326780* v10=Base10_140326780(p);v10->pBuffer=b;v10->nState=b==nullptr;
 Base0_140326780(p)->pVTable=g_00000001417320B8;Base0_140326780(p)->pVTable=g_00000001417320E8;
 b->pVTable=g_0000000141732118;b->p08=nullptr;b->p10=nullptr;b->p18=nullptr;b->pStart=nullptr;b->pCursor=nullptr;b->p30=nullptr;
 b->pBuffer=b->aBuffer;b->nLength=0;b->nCapacity=(long long)0x800000000000000Full;b->aBuffer[0]=0;b->nMode=0x18;return p;
}
```
