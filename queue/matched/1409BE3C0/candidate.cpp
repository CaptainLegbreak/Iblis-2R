struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct DefaultAllocator{const void*pVtbl;};
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern const char g_00000001417615F8[]; // 0x00000001417615F8
inline IAllocator*GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
struct Base{const void*vtable;char unknown[0x148];
~Base(); // 0x00000001409B4C60
// iblis: differs actual base destructor this-entry uses RCX self, same physical input as canonical void(void*); automatic base/member destruction retains observed vtable-before-member lifetime.
};
struct Buffer{void*data;unsigned long long count;long long capacity;~Buffer(){count=0;if(capacity>=0){auto p=data;sub_0000000140BB4BD0()->Free(p);data=nullptr;}}};
struct Owner:Base{Buffer buffer;~Owner(){vtable=g_00000001417615F8;}};// Inferred deleting destructor and actual owner allocation interface.
// 0x00000001409BE3C0
Owner* sub_00000001409BE3C0(Owner*self,unsigned flags){self->~Owner();if(flags&1)GetAllocator()->Free(self);return self;}


