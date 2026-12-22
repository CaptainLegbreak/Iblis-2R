struct sub_00000001408BBD80Args;
void sub_00000001408BBCD0(sub_00000001408BBD80Args* pArgs);   // 0x00000001408BBCD0

void sub_00000001408BBD70();   // 0x00000001408BBD70
void sub_00000001408BBDB0();   // 0x00000001408BBDB0

// A member-function value: the code and its this-adjustment.
struct Method_1408A9AF0
{
    void (*pfnCode)();                      // 0x00
    long long nAdjust;                      // 0x08
};

struct Entry_1408A9AF0
{
    char a[0x10];
};

struct Method_1408A9AF0;

// What 0x1401B3D10 hands back.
struct Position_1401B3D10
{
    void* p;
    Position_1401B3D10() {}
};

struct Storage_1408A9AF0
{
    Entry_1408A9AF0* pBegin;                // 0x00
    Entry_1408A9AF0* pEnd;                  // 0x08

    Position_1401B3D10 sub_00000001401B3D10(Entry_1408A9AF0* pAt, Method_1408A9AF0 tMethod);   // 0x00000001401B3D10
};

// A bound call on the storage: the method to run and the storage.
struct Binding_1408A9AF0
{
    Method_1408A9AF0 tMethod;               // 0x00
    Storage_1408A9AF0* pStorage;            // 0x10

    Binding_1408A9AF0(const Method_1408A9AF0& tFrom, Storage_1408A9AF0* p) : tMethod(tFrom), pStorage(p) {}
};

struct Ring_1408A9AF0
{
    long long nCount;                       // 0x00
    Storage_1408A9AF0* pStorage;            // 0x08

    Binding_1408A9AF0 sub_00000001408A9AF0();
};

// Prepares the ring, runs the first method over its last nCount entries and returns a binding of the second method
// to the storage.
// 0x00000001408A9AF0
Binding_1408A9AF0 Ring_1408A9AF0::sub_00000001408A9AF0()
{
    sub_00000001408BBCD0(reinterpret_cast<sub_00000001408BBD80Args*>(this));
    Method_1408A9AF0 tFirst = { sub_00000001408BBD70, 0 };
    pStorage->sub_00000001401B3D10(pStorage->pEnd + nCount * -1, tFirst);
    tFirst.pfnCode = sub_00000001408BBDB0;
    tFirst.nAdjust = 0;
    return Binding_1408A9AF0(tFirst, pStorage);
}
