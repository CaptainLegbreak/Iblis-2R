struct sub_140BABC10_Object{char pad0[0x18];int nRefCount;};
struct sub_140BABC10_Funcs{void*pUnk0[4];void(*pfnRelease)(sub_140BABC10_Object*);void*slots[4];void(*ReleaseOther)(void*);};
extern sub_140BABC10_Funcs*g_0000000141DEB0E8; // 0x0000000141DEB0E8
using FreeFunc=void(*)(void*);
extern FreeFunc gpfn_0000000141997548; // 0x0000000141997548
struct Nested_BAFC20{void*first;void*pad8;void*second;void*pad18;void*third;};
struct Object_BAFC20{void*pad0;unsigned int flags,padC;sub_140BABC10_Object*first;void*second;char pad20[0x30];Nested_BAFC20*nested;void*owned58;unsigned long long size;void*owned68;unsigned long long pad70;unsigned int flags78;};
// Non-original inferred cleanup prefix, function-table ownership ABI; identity unpinned.
// 0x0000000140BAFC20
void sub_0000000140BAFC20(Object_BAFC20*p){if(p->second){g_0000000141DEB0E8->ReleaseOther(p->second);gpfn_0000000141997548(p->second);p->second=nullptr;}if(p->first){g_0000000141DEB0E8->pfnRelease(p->first);gpfn_0000000141997548(p->first);p->first=nullptr;}if(auto n=p->nested){gpfn_0000000141997548(n->first);n->first=nullptr;gpfn_0000000141997548(n->third);n->third=nullptr;gpfn_0000000141997548(n->second);n->second=nullptr;}p->nested=nullptr;gpfn_0000000141997548(p->owned58);p->owned58=nullptr;gpfn_0000000141997548(p->owned68);p->owned68=nullptr;p->flags=0;p->size=0;p->flags78=0;}
