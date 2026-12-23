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
extern const char g_00000001417E5868[];   // 0x00000001417E5868
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1407146B0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1407146B0()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct SubMessage_14124E410
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Deletable_0000000140714120;
extern Deletable_0000000140714120* Notification_default_instance_;   // 0x0000000141E10118

// A generated message with a string field, two sub-messages and a repeated field.
struct Deletable_0000000140714120 : Base_1407146B0
{
    ProtoString_1413B9650* pString18;           // 0x18
    SubMessage_14124E410* pMessage20;           // 0x20
    SubMessage_14124E410* pMessage28;           // 0x28
    char aRepeated30[0x18];                     // 0x30

    ~Deletable_0000000140714120()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString18 != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417E5868;
            if (pString18)
                delete pString18;
        }
        else
            pVtbl = g_00000001417E5868;
        if (this != Notification_default_instance_)
        {
            if (pMessage20)
                pMessage20->DeletingDestructor(1);
            if (pMessage28)
                pMessage28->DeletingDestructor(1);
        }
        sub_0000000140724520(reinterpret_cast<Array_140724520*>(aRepeated30));
    }
};

// 0x000000014124E410
void sub_000000014124E410(Deletable_0000000140714120* pMessage)
{
    pMessage->~Deletable_0000000140714120();
}
