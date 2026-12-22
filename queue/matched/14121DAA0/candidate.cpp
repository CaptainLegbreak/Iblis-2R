#include "D2R/Allocator.h"
extern void* g_00000001417E05C0[];   // 0x00000001417E05C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_14121DAA0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Message_14121E4C0;
extern Message_14121E4C0* default_instance_;   // 0x0000000141E0FF68
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_14121DAA0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_14121DAA0()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A repeated scalar field: its storage block goes back to the engine allocator.
struct RepeatedField_14121DAA0
{
    int nSize;   // 0x00
    int nTotal;   // 0x04
    struct Rep { int nArenaUnused; int aElements[1]; }* pRep;   // 0x08

    ~RepeatedField_14121DAA0()
    {
        delete pRep;
    }
};

// A generated message with two submessages, a repeated scalar field and a repeated message field.
struct Message_14121DAA0 : Base_14121DAA0
{
    SubMessage_14121DAA0* p18;   // 0x18
    SubMessage_14121DAA0* p20;   // 0x20
    RepeatedField_14121DAA0 tValues;   // 0x28
    char aPad38[8];   // 0x38
    char aItems[0x18];   // 0x40

    ~Message_14121DAA0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)default_instance_)
        {
            pVtbl = g_00000001417E05C0;
            if (p18)
                p18->Delete(1);
            if (p20)
                p20->Delete(1);
        }
        else
            pVtbl = g_00000001417E05C0;
        sub_0000000140724520((Array_140724520*)aItems);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x000000014121DAA0
Message_14121DAA0* sub_000000014121DAA0(Message_14121DAA0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_14121DAA0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
