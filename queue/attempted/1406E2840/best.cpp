#include <new>
struct Object_140629D90;
Object_140629D90* sub_0000000140629D90();   // 0x0000000140629D90
int sub_00000001406DC480(int nKind);   // 0x00000001406DC480
// iblis: differs this caller loads the kind as a whole int (mov ecx, [rdx])

void sub_000000014063E3F0();   // 0x000000014063E3F0
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410

// A value whose first byte is set over a zeroed word.
union Slot_1406E2840
{
    unsigned long long nValue;
    unsigned char nByte;

    Slot_1406E2840(unsigned char n) : nValue(0) { nByte = n; }
};

// A handler entry: two functions, the kind's value and the shared object it works on.
struct Handler_1406E2840
{
    void (*pfnFirst)();                     // 0x00
    Slot_1406E2840 tSlot;                   // 0x08
    void* p10;                              // 0x10
    void (*pfnSecond)(void*, int);          // 0x18  frees the storage
    Object_140629D90* pObject;              // 0x20

    Handler_1406E2840(unsigned char nValue)
        : pfnFirst(sub_000000014063E3F0), tSlot(nValue), pfnSecond(sub_000000014005F410),
          pObject(sub_0000000140629D90())
    {
    }
};

// 0x00000001406E2840
Handler_1406E2840* sub_00000001406E2840(Handler_1406E2840* pResult, const int* pKind)
{
    return new (pResult) Handler_1406E2840((unsigned char)sub_00000001406DC480(*pKind));
}
