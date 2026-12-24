inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator {const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
inline IAllocator* GetAllocator_141463920(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg*); // 0x0000000141488190
extern const char g_00000001417339E8[]; // 0x00000001417339E8
struct String_1400357E0 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_1400357E0(){nSize=0;pData=aBuffer;nCapacity=0x800000000000000full;pData[0]=0;}};
// Non-original constructor prefix view; canonical shared constructor helper receives the same0xA8-byte object.
struct Base_141463920 {const void* table;Base_141463920(){table=g_00000001417339E8;}};
struct Message_141463920:Base_141463920 {String_1400357E0 text;char tail[0xa8-0x30];Message_141463920(){sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(this));}};
struct Owner_141463920 {char unknown[48];unsigned flags;char padding[4];Message_141463920* message;};
// Lazily initializes the flagged nested message.
// 0x0000000141463920
Message_141463920* sub_0000000141463920(Owner_141463920* p){p->flags|=1;if(!p->message){auto memory=GetAllocator_141463920()->Alloc(168,16);p->message=new(memory)Message_141463920;}return p->message;}
