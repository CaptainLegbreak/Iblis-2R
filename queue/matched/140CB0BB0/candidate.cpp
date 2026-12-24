#include <new>

struct IAllocator141998D18
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416B05A8[];   // 0x00000001416B05A8

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* Object_1405FEA10(void* pThis, void* pArg1, void* pArg2);   // 0x00000001405FEA10
// iblis: differs the constructor, called here as a function that gives the object back

struct Widget_140CB0BB0
{
    void** pVtbl;               // 0x000
    char pad008[0x168 - 0x8];
    bool bFlag;                 // 0x168
    char pad169[7];
    void* pData;                // 0x170
    bool bA;                    // 0x178
    bool bB;                    // 0x179
    char pad17A[6];
    char tText[0x28];           // 0x180 (a string)

    Widget_140CB0BB0(void* pArg1, void* pArg2)
    {
        Object_1405FEA10(this, pArg1, pArg2);
        bFlag = false;
        pVtbl = g_00000001416B05A8;
        pData = nullptr;
        bA = false;
        bB = false;
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(tText), "", 0);
    }
};


// Allocates a 0x1A8-byte widget from the UI allocator and constructs it.
// 0x0000000140CB0BB0
Widget_140CB0BB0* sub_0000000140CB0BB0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Allocate(0x1A8, 4);
    return pMemory ? new (pMemory) Widget_140CB0BB0(pArg1, pArg2) : nullptr;
}
