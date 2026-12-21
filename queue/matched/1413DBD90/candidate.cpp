struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern void* g_00000001418073B0[]; // 0x00000001418073B0
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
struct ProtoString_1413B9650{char*pData;unsigned long long nSize;long long nCapacity;};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1413DBD90(ProtoString_1413B9650* text)
{
    if (text != g_0000000141DEAF58 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}
struct Array_140724520 { void* pData; int nSize; int nAllocated; };
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
// A message with three string fields and an inline string member.
struct Message_1413DBD90
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char pad20[0x18];
    ProtoString_1413B9650* p38;       // 0x38
    ProtoString_1413B9650* p40;       // 0x40
    char pad48[0x08];
    ProtoString_1413B9650* p50;       // 0x50
    char pad58[0x08];
    Array_140724520 tArray;           // 0x60
    ~Message_1413DBD90();
};
// 0x00000001413DBD90
Message_1413DBD90::~Message_1413DBD90()
{
    vptr = g_00000001418073B0;
    DestroyString_1413DBD90(p38);
    DestroyString_1413DBD90(p40);
    DestroyString_1413DBD90(p50);
    sub_0000000140724520(&tArray);
    if (nCapacity >= 0)
    {
        auto data = pData;
        sub_0000000140BB4BD0()->Free(data);
    }
    vptr = g_000000014176C5F0;
}
