
## 2r-lanes0406-esk (esk), 2026-12-16 21:11:25

Original-image compatibility: authenticated original88ea guarded runner; recovered/absent ranges excluded. Canonical declarations/layout prefixes copied from verified sources.

8 grounded probes. Baseline266 B; early-return Contains helper258 B; labelled fresh volatile size snapshot262 B, preserving target post-scan reload; placement construction identical262 B, growth helper264 B with different relocation/scheduling, fresh required-count reload265 B,64-bit index265 B,const-reference pointer element262 B. Target keepsold countESI and recomputes next after grow, ours keeps oldEBP and nextEDI, causing extra preserved register/baseR15. Volatile reload is only a non-original diagnostic, not proof of original volatility. Exact sibling7EEFF0 confirms Node reference arrays and Context prefix; no arbitrary padding.
```cpp
#include <string.h>
struct Entry_14077DE40 {void* aValues[3];};
struct EntryArray_14077DE40 {Entry_14077DE40* pData;unsigned nSize,nCapacity;};
struct Context_14077DE40 {char aUnknown00[0x10];EntryArray_14077DE40 tEntries;};
struct Owner_14077DE40 {char aUnknown00[0x28];Context_14077DE40* pContext;};
extern Owner_14077DE40* g_0000000141CFAEF8; // 0x0000000141CFAEF8
struct Array_140775090 {void* pData;unsigned nSize,nCapacity;};
bool sub_0000000140775090(Array_140775090*,unsigned); // 0x0000000140775090
struct Node_14077DD30 {char pad00[0x10];int firstIndex,secondIndex;unsigned unused18,nBase;Array_140775090 references;Array_140775090 combined;};
struct Arena_14077DD30:Context_14077DE40 {char pad20[0x20];void* marker;bool active;};
extern void* g_0000000141D3AFB0; // 0x0000000141D3AFB0
struct _RTL_CRITICAL_SECTION {void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern _RTL_CRITICAL_SECTION g_0000000141D3AF88; // 0x0000000141D3AF88
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
inline void AddReference_14077DD30(Array_140775090* a,Arena_14077DD30* const& root){// non-original: preserve the observed fresh size snapshot after the membership scan.
 unsigned old=*(const volatile unsigned*)&a->nSize;if(old>=a->nCapacity){unsigned next=old+1;unsigned grow;if(!next)grow=8;else{grow=next+8+(next>>1);if(grow<next)return;}if(!sub_0000000140775090(a,grow))return;}a->nSize=old+1;auto slot=(Arena_14077DD30**)a->pData+old;if(slot)*slot=root;}
inline bool Contains_14077DD30(Array_140775090* a,Arena_14077DD30* root){for(unsigned j=0;j<a->nSize;++j)if(((Arena_14077DD30**)a->pData)[j]==root)return true;return false;}
// Finalizes relocated entries, registers reverse references and clears the active allocation context.
// 0x000000014077DD30
void sub_000000014077DD30(char* base){auto root=(Arena_14077DD30*)g_0000000141D3AFB0;
 // non-original: canonical generic entry slot2 stores pointer offsets after relocation.
 root->tEntries.pData[0].aValues[2]=(void*)((char*)root->tEntries.pData[0].aValues[2]-base);
 for(unsigned i=1;i<root->tEntries.nSize;++i){auto e=root->tEntries.pData+i;e->aValues[2]=(void*)((char*)e->aValues[2]-base);auto node=(Node_14077DD30*)e->aValues[1];if(!Contains_14077DD30(&node->references,root))AddReference_14077DD30(&node->references,root);}
 root->marker=*(void**)base;g_0000000141CFAEF8=nullptr;((Arena_14077DD30*)g_0000000141D3AFB0)->active=false;g_0000000141D3AFB0=nullptr;LeaveCriticalSection(&g_0000000141D3AF88);
}

```
