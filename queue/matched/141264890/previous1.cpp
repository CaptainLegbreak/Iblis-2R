#include "D2R/Allocator.h"
extern const char g_00000001417E9350[];   // 0x00000001417E9350
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_141264890
{
    virtual void* Delete(unsigned int nFlags);
};
struct Deletable_0000000141262E60;
extern Deletable_0000000141262E60* default_instance_;   // 0x0000000141E101F8
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_141264890
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141264890()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A repeated scalar field: its storage block goes back to the engine allocator.
struct RepeatedField_141264890
{
    struct Rep { int nArenaUnused; int aElements[1]; }* pRep;   // 0x00
    int nSize;   // 0x08
    int nTotal;   // 0x0C

    ~RepeatedField_141264890()
    {
        delete pRep;
    }
};

// A repeated message field.
struct Items_141264890
{
    char aData[0x18];

    ~Items_141264890() { sub_0000000140724520((Array_140724520*)aData); }
};

// A generated message with two submessages, a repeated scalar field and a repeated message field.
struct Message_141264890 : Base_141264890
{
    SubMessage_141264890* p18;   // 0x18
    SubMessage_141264890* p20;   // 0x20
    Items_141264890 tItems;   // 0x28
    RepeatedField_141264890 tValues;   // 0x40

    ~Message_141264890()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if ((void*)this != (void*)default_instance_)
        {
            pVtbl = g_00000001417E9350;
            if (p18)
                p18->Delete(1);
            if (p20)
                p20->Delete(1);
        }
        else
            pVtbl = g_00000001417E9350;
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141264890
Message_141264890* sub_0000000141264890(Message_141264890* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141264890();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
