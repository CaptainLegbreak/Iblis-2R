// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_000000014005D040{char*pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char aBuffer[16];String_000000014005D040(String_000000014005D040&&); // 0x000000014005D040
~String_000000014005D040(){if(!bNotOwned){auto p=pData;sub_0000000140B3AC60()->Free(p);}}};
extern void* g_000000014162B7F8[]; // 0x000000014162B7F8
extern void* g_00000001416D0F68[]; // 0x00000001416D0F68
struct Captures_14107D8A0{unsigned long long nId;String_000000014005D040 text;void*tail;};
struct Holder_14107D8A0;
struct Callable_14107D8A0{static void*operator new(unsigned long long,Holder_14107D8A0*);void**vptr;unsigned long long nId;String_000000014005D040 text;void*tail;Callable_14107D8A0(Captures_14107D8A0&c):vptr(g_000000014162B7F8),nId(c.nId),text(static_cast<String_000000014005D040&&>(c.text)),tail(c.tail){vptr=g_00000001416D0F68;}};
struct Holder_14107D8A0{unsigned long long tag;Holder_14107D8A0(Captures_14107D8A0);};
// non-original: owner-aware allocation interface retains the observed tagged-storage publication before construction.
inline void*Callable_14107D8A0::operator new(unsigned long long size,Holder_14107D8A0*h){auto allocator=sub_0000000140B3AC60();auto memory=allocator->Allocate(size,16);__assume(memory!=nullptr);if(memory!=h)h->tag=reinterpret_cast<unsigned long long>(memory)|1;return memory;}
// 0x000000014107D8A0
Holder_14107D8A0::Holder_14107D8A0(Captures_14107D8A0 c){tag=1;new(this)Callable_14107D8A0(c);}
