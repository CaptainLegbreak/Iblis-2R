struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern const char g_00000001417ED698[]; // 0x00000001417ED698
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
struct ProtoString_1413B9650{char*pData;unsigned long long nSize;long long nCapacity;};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
inline IAllocator* GetAllocator(){auto p=g_0000000141F2E780;if(!p){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;p=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);g_0000000141F2E780=p;}return p;}

struct Metadata_140A7CCF0
{
    void* pData;
    Metadata_140A7CCF0::~Metadata_140A7CCF0();   // 0x0000000140A7CCF0
};

struct MessageBase_141287C00
{
    const void* vptr;
    ~MessageBase_141287C00() { vptr = g_000000014176C5F0; }
};

struct Message_141287C00 : MessageBase_141287C00
{
    Metadata_140A7CCF0 metadata;        // 0x08
    unsigned long long gap10;           // 0x10
    ProtoString_1413B9650* text;        // 0x18
    ~Message_141287C00();
};

// Message destructor: deletes the string unless it is the shared empty one; the metadata and base run after.
// 0x0000000141287C00
Message_141287C00::~Message_141287C00()
{
    ProtoString_1413B9650* pText = text;
    bool bOwned = pText != g_0000000141DEAF58;
    vptr = g_00000001417ED698;
    if (bOwned && pText)
    {
        if (pText->nCapacity >= 0)
        {
            char* pData = pText->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        GetAllocator()->Free(pText);
    }
}
