union Tagged14005F1C0{unsigned char bHeap:1;unsigned __int64 nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
extern void* g_00000001416DE220[]; // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
struct Message;
extern Message* ChannelId_default_instance_; // 0x0000000141D207F0
struct Owned_1410854C0{virtual void* Destroy(unsigned int);};
struct Callback_1410854C0{virtual void Destroy(int);};
struct Message_1410854C0 {const void* vtable;void* metadata;unsigned __int64 unknown;Owned_1410854C0* owned;unsigned __int64 tail;};
struct Object_1410854C0 {void* unknown;Message_1410854C0 base;Message_1410854C0 message;unsigned __int64 unknown58;Tagged14005F1C0 callback;};
// non-original: inferred composed message/callable destructor and actual generated-message cleanup.
// 0x00000001410854C0
void sub_00000001410854C0(Object_1410854C0* self){
 auto callback=self->callback.bHeap?(Callback_1410854C0*)(self->callback.nValue&~1ull):(Callback_1410854C0*)&self->callback;
 if(callback){callback->Destroy(0);sub_000000014005EF70(&self->callback);}
 auto message=&self->message;
 // non-original: retain generated-message default-instance check before its vtable write.
 if(message!=(void*)ChannelId_default_instance_){message->vtable=(const char*)g_00000001416E0F88;if(message->owned)message->owned->Destroy(1);}else message->vtable=(const char*)g_00000001416E0F88;
 sub_0000000140A02FE0(&message->metadata);message->vtable=g_000000014167F0C8;
 self->base.vtable=g_00000001416DE220;sub_0000000140A02FE0(&self->base.metadata);self->base.vtable=g_000000014167F0C8;
}


