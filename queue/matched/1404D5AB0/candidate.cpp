#include "D2R/Allocator.h"

void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00

struct Entry_1404D5AB0
{
    char data[0xB8];

    __forceinline ~Entry_1404D5AB0() { sub_000000014005FB00(this); }
};

struct Object_1404D5AB0
{
    char unk0x000[0x70];
    Entry_1404D5AB0 a070[2];                // 0x070
    Entry_1404D5AB0 a1E0[4];                // 0x1E0
    Entry_1404D5AB0 a4C0[4];                // 0x4C0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1404D5AB0(Object_1404D5AB0* pObject)
{
    delete pObject;
}

// 0x00000001404D5AB0 thunk vdtor:Object_1404D5AB0
