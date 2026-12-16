struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141806320[];   // 0x0000000141806320

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_1413C8B50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};

struct Object_1413C8B50;
void sub_00000001413C87B0(Object_1413C8B50* pObject);   // 0x00000001413C87B0

struct Object_1413C8B50
{
    Object_1413C8B50() : pVtbl(g_0000000141806320)
    {
        tName.pData = tName.szBuffer;
        tName.nSize = 0;
        tName.nCapacity = 0x800000000000000fULL;
        tName.pData[0] = 0;
        p68 = 0;
        p70 = 0;
        n78 = 0;
        sub_00000001413C87B0(this);
    }

    const void* pVtbl;                      // 0x00
    String_1413C8B50 tName;                 // 0x08
    char pad30[0x38];
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    char pad7C[0x24];
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// Allocates the object from the default allocator and constructs it: an empty inline string, an empty array, then the
// rest through 0x1413C87B0.
// 0x00000001413C8B50
Object_1413C8B50* sub_00000001413C8B50()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(sizeof(Object_1413C8B50), 0x10)) Object_1413C8B50();
}
