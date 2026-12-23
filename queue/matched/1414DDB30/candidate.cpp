#include <new>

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_0000000141513CF0
{
    Object_0000000141513CF0();   // 0x0000000141513CF0
};

inline void* NewObject_1414DDB30()
{
    void* pMemory = GetAllocator()->Alloc(0x50, 16);
    if (pMemory)
        return ((void*)new (pMemory) Object_0000000141513CF0());
    return nullptr;
}

struct Message_1414DDB30
{
    char unk0x00[0x30];
    unsigned int nHasBits;                      // 0x30
    char unk0x34[0x50 - 0x34];
    void* pField;                               // 0x50
};

// Marks the sub-message field present and creates it on first use.
// 0x00000001414DDB30
void* sub_00000001414DDB30(Message_1414DDB30* pMessage)
{
    pMessage->nHasBits |= 8;
    if (!pMessage->pField)
        pMessage->pField = NewObject_1414DDB30();
    return pMessage->pField;
}
