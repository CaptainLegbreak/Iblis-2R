struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct DefaultAllocator{const void*pVtbl;};
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern const char g_000000014169B820[]; // 0x000000014169B820
extern const char g_0000000141674810[]; // 0x0000000141674810
inline IAllocator*GetAllocator(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);}return g_pAllocator;}
struct Base{const void*vtable;char unknown[0x140];
~Base(); // 0x0000000140942010
// iblis: differs actual base destructor this-entry uses RCX self, same physical input as canonical void(void*); automatic base/member destruction retains observed vtable-before-member lifetime.
};
struct Buffer{void*data;unsigned long long count;long long capacity;~Buffer(){count=0;if(capacity>=0){auto p=data;sub_0000000140B3AC60()->Free(p);data=nullptr;}}};
struct Owner:Base{Buffer buffer;~Owner(){vtable=g_0000000141674810;}};// Inferred deleting destructor and actual owner allocation interface.
// 0x000000014095B450
Owner* sub_000000014095B450(Owner*self,unsigned flags){self->~Owner();if(flags&1)GetAllocator()->Free(self);return self;}


