inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator {const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator_1414F1F50(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg*); // 0x00000001415167D0
extern const char g_0000000141820868[]; // 0x0000000141820868
struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890(){nSize=0;pData=aBuffer;nCapacity=0x800000000000000full;pData[0]=0;}};
// Non-original constructor prefix view; canonical shared constructor helper receives the same0xA8-byte object.
struct Base_1414F1F50 {const void* table;Base_1414F1F50(){table=g_0000000141820868;}};
struct Message_1414F1F50:Base_1414F1F50 {String_140035890 text;char tail[0xa8-0x30];Message_1414F1F50(){sub_00000001415167D0(reinterpret_cast<sub_00000001415167D0_Msg*>(this));}};
struct Owner_1414F1F50 {char unknown[48];unsigned flags;char padding[4];Message_1414F1F50* message;};
// Lazily initializes the flagged nested message.
// 0x00000001414F1F50
Message_1414F1F50* sub_00000001414F1F50(Owner_1414F1F50* p){p->flags|=1;if(!p->message){auto memory=GetAllocator_1414F1F50()->Alloc(168,16);p->message=new(memory)Message_1414F1F50;}return p->message;}
