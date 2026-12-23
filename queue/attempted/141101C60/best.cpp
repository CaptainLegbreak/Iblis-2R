// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_000000014005D060{char*pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char aBuffer[16];String_000000014005D060(String_000000014005D060&&); // 0x000000014005D060
~String_000000014005D060(){if(!bNotOwned){auto p=pData;sub_0000000140BB4BD0()->Free(p);}}};
extern void* g_0000000141717548[]; // 0x0000000141717548
extern void* g_00000001417BE4E8[]; // 0x00000001417BE4E8
struct Captures_141101C60{unsigned long long nId;String_000000014005D060 text;void*tail;};
struct Holder_141101C60;
struct Callable_141101C60{static void*operator new(unsigned long long,Holder_141101C60*);void**vptr;unsigned long long nId;String_000000014005D060 text;void*tail;Callable_141101C60(Captures_141101C60&c):vptr(g_0000000141717548),nId(c.nId),text(static_cast<String_000000014005D060&&>(c.text)),tail(c.tail){vptr=g_00000001417BE4E8;}};
struct Holder_141101C60{unsigned long long tag;Holder_141101C60(Captures_141101C60);};
// non-original: owner-aware allocation interface retains the observed tagged-storage publication before construction.
inline void*Callable_141101C60::operator new(unsigned long long size,Holder_141101C60*h){auto allocator=sub_0000000140BB4BD0();auto memory=allocator->Allocate(size,16);__assume(memory!=nullptr);if(memory!=h)h->tag=reinterpret_cast<unsigned long long>(memory)|1;return memory;}
// 0x0000000141101C60
Holder_141101C60::Holder_141101C60(Captures_141101C60 c){tag=1;new(this)Callable_141101C60(c);}
