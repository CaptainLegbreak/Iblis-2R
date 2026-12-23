union Tagged14005F1C0{unsigned char bHeap:1;unsigned __int64 nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
extern void* g_00000001417CBF80[]; // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
struct Message;
extern Message* ChannelId_default_instance_; // 0x0000000141E0F9B8
struct Owned_141109880{virtual void* Destroy(unsigned int);};
struct Callback_141109880{virtual void Destroy(int);};
struct Message_141109880 {const void* vtable;void* metadata;unsigned __int64 unknown;Owned_141109880* owned;unsigned __int64 tail;};
struct Object_141109880 {void* unknown;Message_141109880 base;Message_141109880 message;unsigned __int64 unknown58;Tagged14005F1C0 callback;};
// non-original: inferred composed message/callable destructor and actual generated-message cleanup.
// 0x0000000141109880
void sub_0000000141109880(Object_141109880* self){
 auto callback=self->callback.bHeap?(Callback_141109880*)(self->callback.nValue&~1ull):(Callback_141109880*)&self->callback;
 if(callback){callback->Destroy(0);sub_000000014005F1C0(&self->callback);}
 auto message=&self->message;
 // non-original: retain generated-message default-instance check before its vtable write.
 if(message!=(void*)ChannelId_default_instance_){message->vtable=(const char*)g_00000001417CE390;if(message->owned)message->owned->Destroy(1);}else message->vtable=(const char*)g_00000001417CE390;
 sub_0000000140A7CCF0(&message->metadata);message->vtable=g_000000014176C5F0;
 self->base.vtable=g_00000001417CBF80;sub_0000000140A7CCF0(&self->base.metadata);self->base.vtable=g_000000014176C5F0;
}


