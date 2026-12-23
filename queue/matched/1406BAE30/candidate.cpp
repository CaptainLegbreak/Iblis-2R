#include <new>
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

class Heap_1401906B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141745610[];   // 0x0000000141745610

void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Obj_1406BA0D0 { int n0; int nA; int nB; };
Obj_1406BA0D0* sub_00000001406BA0D0(Obj_1406BA0D0* pThis);   // 0x00000001406BA0D0

struct Limits_1406BAE30
{
    int n0;
    int n4 = 0;
    int n8 = 0;
    int nC = 0;
};

struct Widget_1406BAE30
{
    void** pVtbl;                           // 0x00
    char a08[0x80];
    Obj_1406BA0D0 aSlots[4];                // 0x88
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    Limits_1406BAE30 tLimits;               // 0xC0
    bool bD0;                               // 0xD0
};

// Allocates the widget from the UI heap, runs the base constructor with the two arguments, installs the derived
// vtable and sets the four slots and the limits up.
// 0x00000001406BAE30
Widget_1406BAE30* sub_00000001406BAE30(void* pOwner, void* pFirst, void* pSecond)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [=]() mutable -> Widget_1406BAE30*
    {
        void* pMemory = ((Heap_1401906B0*)((char*)&g_0000000141A87F18))->Alloc(0xD8, 4);
        if (pMemory)
        {
            sub_0000000140666EE0(pMemory, pFirst, pSecond);
            Widget_1406BAE30* pWidget = (Widget_1406BAE30*)pMemory;
            pWidget->pVtbl = g_0000000141745610;
            memset(pWidget->aSlots, 0, sizeof(pWidget->aSlots));
            for (int i = 0; i < 4; ++i)
                sub_00000001406BA0D0(&pWidget->aSlots[i]);
            pWidget->nBC = 100;
            pWidget->nB8 = 0;
            new (&pWidget->tLimits) Limits_1406BAE30();
            pWidget->bD0 = false;
            return pWidget;
        }
        return 0;
    }();
}
