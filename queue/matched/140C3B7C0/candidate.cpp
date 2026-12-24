#include <new>

class Heap_140C3B7C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

struct D2Object140CB0CD0Strc;
struct Node_140C3B7C0
{
    char pad00[0x10];
    Node_140C3B7C0* pParent;                // 0x10
};
struct Tabs_140C3B7C0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual Node_140C3B7C0* GetFocusNode();
    char pad008[0xDC4 - 0x8];
    int nCurrentTab;                        // 0xDC4
};
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
Node_140C3B7C0* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs returns the focused node
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_140C3B7C0
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_140C3B7C0(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_140C3B7C0& operator=(const OptionalInt_140C3B7C0& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) int(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};
extern OptionalInt_140C3B7C0 g_0000000141DBBC28;   // 0x0000000141DBBC28
extern void* g_00000001416A7998[];   // 0x00000001416A7998

struct Panel_140C3B7C0
{
    void** pVtbl;                           // 0x00
    char pad08[0x51 - 0x8];
    bool bRememberTab;                      // 0x51
};

// Scalar deleting destructor (compiler-made in the original): when the panel remembers its tab and the focus is
// inside its "Tabs" child, saves the current tab; runs the base destructor, then frees when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140C3B7C0
void* sub_0000000140C3B7C0(Panel_140C3B7C0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416A7998;
    if (pThis->bRememberTab)
    {
        Tabs_140C3B7C0* pTabs = static_cast<Tabs_140C3B7C0*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(pThis)), "Tabs")));
        if (pTabs)
        {
            Node_140C3B7C0* pFocus = sub_00000001405F8B00();
            for (Node_140C3B7C0* pNode = pTabs->GetFocusNode(); pNode; pNode = pNode->pParent)
            {
                if (pNode == pFocus)
                {
                    g_0000000141DBBC28 = pTabs->nCurrentTab;
                    break;
                }
            }
        }
    }
    reinterpret_cast<Widget_1405FEA90*>(pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C3B7C0*)((char*)&g_0000000141998D18))->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x9D8);
    }
    return pThis;
}
