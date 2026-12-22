#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// A generated message with 7 string fields.
struct Message_1415220C0
{
    char aPad00[0x38];   // 0x00
    ProtoString_1413B9650* pString38;   // 0x38
    ProtoString_1413B9650* pString40;   // 0x40
    char aPad48[0x8];   // 0x48
    ProtoString_1413B9650* pString50;   // 0x50
    ProtoString_1413B9650* pString58;   // 0x58
    char aPad60[0x8];   // 0x60
    ProtoString_1413B9650* pString68;   // 0x68
    ProtoString_1413B9650* pString70;   // 0x70
    char aPad78[0x18];   // 0x78
    ProtoString_1413B9650* pString90;   // 0x90

    void SharedDtor();
};

// Frees the strings of its own that the message holds.
// 0x00000001415220C0
void Message_1415220C0::SharedDtor()
{
    if (pString38 != g_0000000141DEAF58)
        delete pString38;
    if (pString40 != g_0000000141DEAF58)
        delete pString40;
    if (pString50 != g_0000000141DEAF58)
        delete pString50;
    if (pString58 != g_0000000141DEAF58)
        delete pString58;
    if (pString68 != g_0000000141DEAF58)
        delete pString68;
    if (pString70 != g_0000000141DEAF58)
        delete pString70;
    if (pString90 != g_0000000141DEAF58)
        delete pString90;
}
