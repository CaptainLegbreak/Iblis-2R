#include <new>
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_14141BE80
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14141BE80()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

extern const char g_000000014180D168[];   // 0x000000014180D168

// A generated protobuf (2.x) message, 0x40 bytes.
struct Message_14141BE80
{
    const void* pVtbl;                         // 0x00
    LiteString_14141BE80 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    int n38;                                   // 0x38
    int n3C;                                   // 0x3C

    Message_14141BE80()
        : pVtbl(g_000000014180D168)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct RepeatedPtrField_14015C740{Message_14141BE80** data;int index,count,capacity;};
void sub_0000000140A692E0(RepeatedPtrField_14015C740*,int); // 0x0000000140A692E0

// RepeatedPtrField::Add: reuses a cleared element when one is left, otherwise grows the array if it is full and
// appends a new message.
// 0x000000014141BE80
Message_14141BE80* sub_000000014141BE80(RepeatedPtrField_14015C740* pool)
{
    if (pool->index < pool->count)
        return pool->data[pool->index++];
    if (pool->count == pool->capacity)
        sub_0000000140A692E0(pool, pool->capacity + 1);
    auto raw = (Message_14141BE80*)GetAllocator()->Allocate(0x40, 16);
    Message_14141BE80* object = raw ? new (raw) Message_14141BE80 : nullptr;
    ++pool->count;
    pool->data[pool->index] = object;
    ++pool->index;
    return object;
}
