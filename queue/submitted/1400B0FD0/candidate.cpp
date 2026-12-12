// Compiler-made destructor of a record of three dynamic arrays, written as a plain function: the members go in reverse
// order. 0x14005CC30 frees an array of 0x28-byte elements, 0x1400BC7C0 one of 0x10-byte elements; a negative
// capacity means the storage is not owned.
struct DynArray
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10
};

struct ArrayRecord
{
    DynArray tFirst;                        // 0x00
    DynArray tSecond;                       // 0x18
    DynArray tThird;                        // 0x30
};

void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
void sub_00000001400BC7C0(DynArray* pArray);   // 0x00000001400BC7C0

// 0x00000001400B0FD0
void sub_00000001400B0FD0(ArrayRecord* pRecord)
{
    sub_00000001400BC7C0(&pRecord->tThird);
    sub_000000014005CC30(&pRecord->tSecond);
    sub_000000014005CC30(&pRecord->tFirst);
}
