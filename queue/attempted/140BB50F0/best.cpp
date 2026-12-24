#include <string.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    static void* operator new(unsigned long long nSize) { return GetAllocator()->Allocate(nSize, 0x10); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};

// assigns from text and length
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct Message_140BB50F0
{
    char pad00[0x18];
    ProtoString_14132B2C0* pValue;          // 0x18, the oneof's storage
    int nValueCase;                         // 0x20

    void ClearValue()
    {
        switch (nValueCase)
        {
        case 4:
        case 5:
            delete pValue;
            break;
        }
    }
    void sub_0000000140BB50F0(const char* szValue);
};

// set_ of a string member of the oneof (case 4): switches the oneof to it with a fresh string, then copies the text in.
// 0x0000000140BB50F0
void Message_140BB50F0::sub_0000000140BB50F0(const char* szValue)
{
    if (nValueCase != 4)
    {
        ClearValue();
        nValueCase = 4;
        pValue = new ProtoString_14132B2C0;
    }
    unsigned long long nLength = 0;
    if (*szValue)
        nLength = strlen(szValue);
    sub_00000001400648B0(pValue, szValue, nLength);
}
