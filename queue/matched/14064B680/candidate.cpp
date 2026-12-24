#include <new>
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

class Heap_140159950
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141658A38[];   // 0x0000000141658A38

void* sub_00000001405F75A0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405F75A0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Obj_14064A920 { int n0; int nA; int nB; };
Obj_14064A920* sub_000000014064A920(Obj_14064A920* pThis);   // 0x000000014064A920

struct Limits_14064B680
{
    int n0;
    int n4 = 0;
    int n8 = 0;
    int nC = 0;
};

struct Widget_14064B680
{
    void** pVtbl;                           // 0x00
    char a08[0x80];
    Obj_14064A920 aSlots[4];                // 0x88
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    Limits_14064B680 tLimits;               // 0xC0
    bool bD0;                               // 0xD0
};

// Allocates the widget from the UI heap, runs the base constructor with the two arguments, installs the derived
// vtable and sets the four slots and the limits up.
// 0x000000014064B680
Widget_14064B680* sub_000000014064B680(void* pOwner, void* pFirst, void* pSecond)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [=]() mutable -> Widget_14064B680*
    {
        void* pMemory = ((Heap_140159950*)((char*)&g_0000000141998D18))->Alloc(0xD8, 4);
        if (pMemory)
        {
            sub_00000001405F75A0(pMemory, pFirst, pSecond);
            Widget_14064B680* pWidget = (Widget_14064B680*)pMemory;
            pWidget->pVtbl = g_0000000141658A38;
            memset(pWidget->aSlots, 0, sizeof(pWidget->aSlots));
            for (int i = 0; i < 4; ++i)
                sub_000000014064A920(&pWidget->aSlots[i]);
            pWidget->nBC = 100;
            pWidget->nB8 = 0;
            new (&pWidget->tLimits) Limits_14064B680();
            pWidget->bD0 = false;
            return pWidget;
        }
        return 0;
    }();
}
