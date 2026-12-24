#include <new>
// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived members (an empty inline string at +0x170 among them).
class Heap_1401223B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
extern void* g_00000001416AD940[];   // 0x00000001416AD940
void* sub_00000001405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
struct String_140C843B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: inline storage
    char aBuffer[16];                       // 0x18
};
struct Object_140C843B0
{
    void** pVtbl;                           // 0x000
    char aUnk008[0x160];
    void* p168;                             // 0x168
    String_140C843B0 tName;                 // 0x170
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8

    Object_140C843B0(void* pFirst, void* pSecond)
    {
        sub_00000001405FEA10(this, pFirst, pSecond);
        pVtbl = g_00000001416AD940;
        p168 = 0;
        tName.pData = tName.aBuffer;
        tName.nSize = 0;
        tName.nCapacity = 0x800000000000000Full;
        tName.aBuffer[0] = 0;
        p198 = 0;
        p1A0 = 0;
        p1A8 = 0;
    }
};
// 0x0000000140C843B0
void* sub_0000000140C843B0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1401223B0*)g_0000000141998D18)->Alloc(0x1B0, 4);
    return pMemory ? new (pMemory) Object_140C843B0(pFirst, pSecond) : nullptr;
}
