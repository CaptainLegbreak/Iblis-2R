union Tagged14005F1C0{unsigned char bHeap:1;unsigned __int64 nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
extern void* g_00000001416DE220[]; // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
struct Message;
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer_141084030 {void* pData;unsigned __int64 nSize;__int64 nCapacity;};
extern Message* ChannelId_default_instance_; // 0x0000000141D207F0
struct Owned_141084030{virtual void* Destroy(unsigned int);};
struct Callback_141084030{virtual void Destroy(int);};
struct Message_141084030 {const void* vtable;void* metadata;unsigned __int64 unknown;Owned_141084030* owned;unsigned __int64 tail;};
struct Object_141084030 {void* unknown;Message_141084030 base;Message_141084030 message;Buffer_141084030 buffer;unsigned __int64 unknown70[2];Tagged14005F1C0 callback;};
// Destructor: the callback, the owned buffer at 0x58, then the two generated-message members.
// 0x0000000141084030
void sub_0000000141084030(Object_141084030* self){
 auto callback=self->callback.bHeap?(Callback_141084030*)(self->callback.nValue&~1ull):(Callback_141084030*)&self->callback;
 if(callback){callback->Destroy(0);sub_000000014005EF70(&self->callback);}
 if(self->buffer.nCapacity>=0){void* data=self->buffer.pData;sub_0000000140B3AC60()->Free(data);}
 auto message=&self->message;
 // non-original: retain generated-message default-instance check before its vtable write.
 if(message!=(void*)ChannelId_default_instance_){message->vtable=(const char*)g_00000001416E0F88;if(message->owned)message->owned->Destroy(1);}else message->vtable=(const char*)g_00000001416E0F88;
 sub_0000000140A02FE0(&message->metadata);message->vtable=g_000000014167F0C8;
 self->base.vtable=g_00000001416DE220;sub_0000000140A02FE0(&self->base.metadata);self->base.vtable=g_000000014167F0C8;
}


