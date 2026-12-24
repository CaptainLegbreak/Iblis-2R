struct sub_00000001408BBD80Args;
void sub_000000014084A7D0(sub_00000001408BBD80Args* pArgs);   // 0x000000014084A7D0

void sub_000000014084A870();   // 0x000000014084A870
void sub_000000014084A8B0();   // 0x000000014084A8B0

// A member-function value: the code and its this-adjustment.
struct Method_1408386F0
{
    void (*pfnCode)();                      // 0x00
    long long nAdjust;                      // 0x08
};

struct Entry_1408386F0
{
    char a[0x10];
};

struct Method_1408386F0;

// What 0x1401763C0 hands back.
struct Position_1401763C0
{
    void* p;
    Position_1401763C0() {}
};

struct Storage_1408386F0
{
    Entry_1408386F0* pBegin;                // 0x00
    Entry_1408386F0* pEnd;                  // 0x08

    Position_1401763C0 sub_00000001401763C0(Entry_1408386F0* pAt, Method_1408386F0 tMethod);   // 0x00000001401763C0
};

// A bound call on the storage: the method to run and the storage.
struct Binding_1408386F0
{
    Method_1408386F0 tMethod;               // 0x00
    Storage_1408386F0* pStorage;            // 0x10

    Binding_1408386F0(const Method_1408386F0& tFrom, Storage_1408386F0* p) : tMethod(tFrom), pStorage(p) {}
};

struct Ring_1408386F0
{
    long long nCount;                       // 0x00
    Storage_1408386F0* pStorage;            // 0x08

    Binding_1408386F0 sub_00000001408386F0();
};

// Prepares the ring, runs the first method over its last nCount entries and returns a binding of the second method
// to the storage.
// 0x00000001408386F0
Binding_1408386F0 Ring_1408386F0::sub_00000001408386F0()
{
    sub_000000014084A7D0(reinterpret_cast<sub_00000001408BBD80Args*>(this));
    Method_1408386F0 tFirst = { sub_000000014084A870, 0 };
    pStorage->sub_00000001401763C0(pStorage->pEnd + nCount * -1, tFirst);
    tFirst.pfnCode = sub_000000014084A8B0;
    tFirst.nAdjust = 0;
    return Binding_1408386F0(tFirst, pStorage);
}
