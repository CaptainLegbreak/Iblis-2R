#include <string.h>
struct Entry_1407EEF60 {void* aValues[3];};
struct EntryArray_1407EEF60 {Entry_1407EEF60* pData;unsigned nSize,nCapacity;};
struct Context_1407EEF60 {char aUnknown00[0x10];EntryArray_1407EEF60 tEntries;};
struct Owner_1407EEF60 {char aUnknown00[0x28];Context_1407EEF60* pContext;};
extern Owner_1407EEF60* g_0000000141DEA108; // 0x0000000141DEA108
struct Array_1407E61B0 {void* pData;unsigned nSize,nCapacity;};
bool sub_00000001407E61B0(Array_1407E61B0*,unsigned); // 0x00000001407E61B0
struct Node_1407EEE50 {char pad00[0x10];int firstIndex,secondIndex;unsigned unused18,nBase;Array_1407E61B0 references;Array_1407E61B0 combined;};
struct Arena_1407EEE50:Context_1407EEF60 {char pad20[0x20];void* marker;bool active;};
extern void* g_0000000141E2A260; // 0x0000000141E2A260
struct _RTL_CRITICAL_SECTION {void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long long SpinCount;};
extern _RTL_CRITICAL_SECTION g_0000000141E2A238; // 0x0000000141E2A238
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
inline void AddReference_1407EEE50(Array_1407E61B0* a,Arena_1407EEE50* root){// non-original: preserve the observed fresh size snapshot after the membership scan.
 unsigned long long old=*(const volatile unsigned*)&a->nSize;if(old>=a->nCapacity){unsigned next=old+1;unsigned grow;if(!next)grow=8;else{grow=next+8+(next>>1);if(grow<next)return;}if(!sub_00000001407E61B0(a,grow))return;}a->nSize=old+1;auto slot=(Arena_1407EEE50**)a->pData+old;if(slot)*slot=root;}
inline bool Contains_1407EEE50(Array_1407E61B0* a,Arena_1407EEE50* root){for(unsigned j=0;j<a->nSize;++j)if(((Arena_1407EEE50**)a->pData)[j]==root)return true;return false;}
// Finalizes relocated entries, registers reverse references and clears the active allocation context.
// 0x00000001407EEE50
void sub_00000001407EEE50(char* base){auto root=(Arena_1407EEE50*)g_0000000141E2A260;
 // non-original: canonical generic entry slot2 stores pointer offsets after relocation.
 root->tEntries.pData[0].aValues[2]=(void*)((char*)root->tEntries.pData[0].aValues[2]-base);
 for(unsigned i=1;i<root->tEntries.nSize;++i){auto e=root->tEntries.pData+i;e->aValues[2]=(void*)((char*)e->aValues[2]-base);auto node=(Node_1407EEE50*)e->aValues[1];if(!Contains_1407EEE50(&node->references,root))AddReference_1407EEE50(&node->references,root);}
 root->marker=*(void**)base;g_0000000141DEA108=nullptr;((Arena_1407EEE50*)g_0000000141E2A260)->active=false;g_0000000141E2A260=nullptr;LeaveCriticalSection(&g_0000000141E2A238);
}
