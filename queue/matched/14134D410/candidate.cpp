struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern const char g_000000014169B820[]; // 0x000000014169B820
extern void* g_000000014171A328[]; // 0x000000014171A328
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
struct ProtoString_14132B2C0{char*pData;unsigned long long nSize;long long nCapacity;};
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
inline IAllocator* GetAllocator(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);}return g_pAllocator;}
// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_14134D410(ProtoString_14132B2C0* text)
{
    if (text != g_0000000141CFBD30 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140B3AC60()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}
struct Array_1406B4820 { void* pData; int nSize; int nAllocated; };
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
// A message with three string fields and an inline string member.
struct Message_14134D410
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char pad20[0x18];
    ProtoString_14132B2C0* p38;       // 0x38
    ProtoString_14132B2C0* p40;       // 0x40
    char pad48[0x08];
    ProtoString_14132B2C0* p50;       // 0x50
    char pad58[0x08];
    Array_1406B4820 tArray;           // 0x60
    ~Message_14134D410();
};
// 0x000000014134D410
Message_14134D410::~Message_14134D410()
{
    vptr = g_000000014171A328;
    DestroyString_14134D410(p38);
    DestroyString_14134D410(p40);
    DestroyString_14134D410(p50);
    sub_00000001406B4820(&tArray);
    if (nCapacity >= 0)
    {
        auto data = pData;
        sub_0000000140B3AC60()->Free(data);
    }
    vptr = g_000000014167F0C8;
}
