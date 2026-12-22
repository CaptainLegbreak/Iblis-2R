#include "D2R/Allocator.h"

void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00

struct Entry_140544350
{
    char data[0xB8];

    __forceinline ~Entry_140544350() { sub_0000000140064A00(this); }
};

struct Object_140544350
{
    char unk0x000[0x70];
    Entry_140544350 a070[2];                // 0x070
    Entry_140544350 a1E0[4];                // 0x1E0
    Entry_140544350 a4C0[4];                // 0x4C0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140544350(Object_140544350* pObject)
{
    delete pObject;
}

// 0x0000000140544350 thunk vdtor:Object_140544350
