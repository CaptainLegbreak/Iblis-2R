union Tagged14005F1C0{unsigned char bHeap:1;unsigned __int64 nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
extern void* g_00000001417CBF80[]; // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
struct Message;
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_1411083F0 {void* pData;unsigned __int64 nSize;__int64 nCapacity;};
extern Message* ChannelId_default_instance_; // 0x0000000141E0F9B8
struct Owned_1411083F0{virtual void* Destroy(unsigned int);};
struct Callback_1411083F0{virtual void Destroy(int);};
struct Message_1411083F0 {const void* vtable;void* metadata;unsigned __int64 unknown;Owned_1411083F0* owned;unsigned __int64 tail;};
struct Object_1411083F0 {void* unknown;Message_1411083F0 base;Message_1411083F0 message;Buffer_1411083F0 buffer;unsigned __int64 unknown70[2];Tagged14005F1C0 callback;};
// Destructor: the callback, the owned buffer at 0x58, then the two generated-message members.
// 0x00000001411083F0
void sub_00000001411083F0(Object_1411083F0* self){
 auto callback=self->callback.bHeap?(Callback_1411083F0*)(self->callback.nValue&~1ull):(Callback_1411083F0*)&self->callback;
 if(callback){callback->Destroy(0);sub_000000014005F1C0(&self->callback);}
 if(self->buffer.nCapacity>=0){void* data=self->buffer.pData;sub_0000000140BB4BD0()->Free(data);}
 auto message=&self->message;
 // non-original: retain generated-message default-instance check before its vtable write.
 if(message!=(void*)ChannelId_default_instance_){message->vtable=(const char*)g_00000001417CE390;if(message->owned)message->owned->Destroy(1);}else message->vtable=(const char*)g_00000001417CE390;
 sub_0000000140A7CCF0(&message->metadata);message->vtable=g_000000014176C5F0;
 self->base.vtable=g_00000001417CBF80;sub_0000000140A7CCF0(&self->base.metadata);self->base.vtable=g_000000014176C5F0;
}


