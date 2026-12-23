struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0

struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern IAllocator*g_pAllocator; // 0x0000000141F2E780
struct Target_88BA30{virtual void Destroy(int);};
struct Function_88BA30{unsigned long long word;char rest[0x20];void Reset(){auto target=(*(unsigned char*)&word&1)?(Target_88BA30*)(word&~1ull):(Target_88BA30*)this;if(target){target->Destroy(0);sub_000000014005F1C0((Tagged14005F1C0*)this);}}};
struct Object_88BA30{char pad0[0x18];void*shared;void*data;unsigned long long size;long long capacity;Function_88BA30 first,second;~Object_88BA30(){second.Reset();first.Reset();if(capacity>=0){auto old=data;sub_0000000140BB4BD0()->Free(old);data=nullptr;}if(shared)sub_000000014098C480((sub_000000014098C480Strc*)shared);}};
// Non-original inferred deleting-dtor ABI and tagged callable prefixes. Explicit callable Reset methods express the observed destruction; wrapper members have trivial C++ destructors.
// 0x000000014088BA30
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags){p->~Object_88BA30();if(flags&1){auto a=g_pAllocator;if(!a){g_DefaultAllocator.pVtbl=g_0000000141788AB8;a=(IAllocator*)&g_DefaultAllocator;g_pAllocator=a;}a->Free(p);}return p;}
