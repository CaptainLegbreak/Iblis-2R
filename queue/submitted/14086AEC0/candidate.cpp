// Builds a named handler record: the handler function, a heap copy of the name (made with the default allocator,
// installed on first use), the sized-delete function and the type descriptor.
#include <new>
#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_14086AEC0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D060(const char* pText)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, *pText ? strlen(pText) : 0);
    }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_14088A810;
Object_14088A810* sub_000000014088A810();   // 0x000000014088A810
void sub_00000001408C4A20();   // 0x00000001408C4A20
void sub_000000014005F410();   // 0x000000014005F410

struct Handler_14086AEC0
{
    void (*pfnHandler)();                       // 0x00
    String_000000014005D060* pName;             // 0x08
    void* p10;                                  // 0x10
    void (*pfnDelete)();                        // 0x18 (the sized delete)
    Object_14088A810* pType;                  // 0x20

    Handler_14086AEC0(const char* const* ppName);
};

// 0x000000014086AEC0
Handler_14086AEC0::Handler_14086AEC0(const char* const* ppName)
{
    String_000000014005D060 tName(*ppName);
    IAllocator* pAllocator = g_0000000141F2E780;
    pfnHandler = sub_00000001408C4A20;
    pName = nullptr;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        g_0000000141F2E780 = pAllocator;
    }
    void* pMemory = pAllocator->Allocate(sizeof(String_000000014005D060), 0x10);
    pName = pMemory ? new (pMemory) String_000000014005D060(static_cast<String_000000014005D060&&>(tName)) : nullptr;
    pfnDelete = sub_000000014005F410;
    pType = sub_000000014088A810();
}
