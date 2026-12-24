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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator_1407F9C80()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D040(const char* pText)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, *pText ? strlen(pText) : 0);
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140819470;
Object_140819470* sub_0000000140819470();   // 0x0000000140819470
void sub_0000000140853520();   // 0x0000000140853520
void sub_0000000140063C80();   // 0x0000000140063C80

struct Handler_1407F9C80
{
    void (*pfnHandler)();                       // 0x00
    String_000000014005D040* pName;             // 0x08
    void* p10;                                  // 0x10
    void (*pfnDelete)();                        // 0x18 (the sized delete)
    Object_140819470* pType;                  // 0x20

    Handler_1407F9C80(const char* const* ppName);
};

// 0x00000001407F9C80
Handler_1407F9C80::Handler_1407F9C80(const char* const* ppName)
{
    String_000000014005D040 tName(*ppName);
    IAllocator* pAllocator = g_pAllocator;
    pfnHandler = sub_0000000140853520;
    pName = nullptr;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    void* pMemory = pAllocator->Allocate(sizeof(String_000000014005D040), 0x10);
    pName = pMemory ? new (pMemory) String_000000014005D040(static_cast<String_000000014005D040&&>(tName)) : nullptr;
    pfnDelete = sub_0000000140063C80;
    pType = sub_0000000140819470();
}
