
## 2r-lanes0406-esk (esk), 2026-12-16 20:53:22

Original-image compatibility: authenticated original88ea via guarded runner; recovered and absent image pages excluded. Fresh batch source review in progress.

Settings merge and 16-byte array append. Real canonical grow and base-settings merge declarations copied. Standard placement new eliminated original null check; tagged non-original placement overload preserves the observed null destination check. Best248 B/28 differing bytes, predominantly destination RSI versus RDI and first pointer-swap RDX versus R8. Manual copy helper, swap orders, method syntax, explicit constructors all tested; reference/pointer copy constructors246 B. No padding/dead branches.11 compiles; retained best source is genuine null-guarded copy logic, not exact.
```cpp
// non-original: tagged placement overload preserves the observed nullable placement construction check.
struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};


#include <new>
#include <utility>
struct Array_140816520 {void* pData;unsigned nSize,nCapacity;};
bool sub_0000000140816520(Array_140816520*,unsigned); // 0x0000000140816520
void sub_00000001407EED70(Settings_1407EED70*,const Settings_1407EED70*); // 0x00000001407EED70
struct Placement_140F07D70 {};
inline void* operator new(unsigned long long,void* p,Placement_140F07D70){return p;}
struct Element_140F07D70 {void* a;void* b;};
struct Settings_140F07D70:Settings_1407EED70 {char pad60[8];unsigned char a68,a69,a6A;char pad6B[5];Array_140816520 items;};
// Merges array entries and explicitly present settings into the destination.
// 0x0000000140F07D70
void sub_0000000140F07D70(Settings_140F07D70* p,Settings_140F07D70* q){
 if(p->items.nSize<q->items.nSize){std::swap(q->items.pData,p->items.pData);std::swap(p->items.nSize,q->items.nSize);std::swap(p->items.nCapacity,q->items.nCapacity);}
 if(q->items.nSize){unsigned total=p->items.nSize+q->items.nSize;if(total<=p->items.nCapacity || sub_0000000140816520(&p->items,total)){
 auto dest=(Element_140F07D70*)p->items.pData+p->items.nSize;auto end=dest+q->items.nSize;auto src=(Element_140F07D70*)q->items.pData;while(dest<end){new(dest,Placement_140F07D70{})Element_140F07D70(*src);++dest;++src;}p->items.nSize=q->items.nSize+p->items.nSize;}}
 if(q->nFlags&4)p->a6A=q->a6A;if(q->nFlags&1)p->a68=q->a68;if(q->nFlags&2)p->a69=q->a69;sub_00000001407EED70(p,q);
}

```
