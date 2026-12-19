#include "D2R/Allocator.h"
#include <new>

typedef unsigned long long size_t;

struct Msg_0000000140733420;
void sub_00000001407333C0(Msg_0000000140733420* pThis);   // 0x00000001407333C0
extern const char g_000000014174D438[];   // 0x000000014174D438

struct Msg_0000000140733420
{
    const void* pVtbl;      // 0x00
    void* pMetadata;        // 0x08
    void* _unk10[2];        // 0x10
    void* pField_20;        // 0x20
    void* pField_28;        // 0x28
    void* _unk30[3];        // 0x30
    void* pField_48;        // 0x48
    void* pField_50;        // 0x50
    void* pField_58;        // 0x58
    void* pField_60;        // 0x60
    void* _unk68[6];        // 0x68

    Msg_0000000140733420()
        : pVtbl(g_000000014174D438), pMetadata(0), pField_20(0), pField_28(0),
          pField_48(0), pField_50(0), pField_58(0), pField_60(0)
    {
        sub_00000001407333C0(this);
    }
};

// 0x0000000140733420
Msg_0000000140733420* sub_0000000140733420()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000140733420), 0x10);
    return pMemory ? new (pMemory) Msg_0000000140733420() : 0;
}
