#include <new>

class Heap_140CB6940
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};

struct D2Object140D33A80Strc;
struct Node_140CB6940
{
    char pad00[0x10];
    Node_140CB6940* pParent;                // 0x10
};
struct Tabs_140CB6940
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
    virtual Node_140CB6940* GetFocusNode();
    char pad008[0xDC4 - 0x8];
    int nCurrentTab;                        // 0xDC4
};
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
Node_140CB6940* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs returns the focused node
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_140CB6940
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_140CB6940(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_140CB6940& operator=(const OptionalInt_140CB6940& tOther)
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
extern OptionalInt_140CB6940 g_0000000141EAB000;   // 0x0000000141EAB000
// iblis: differs this unit's own view of the types; same registers and sizes
extern void* g_0000000141794CF8[];   // 0x0000000141794CF8

struct Panel_140CB6940
{
    void** pVtbl;                           // 0x00
    char pad08[0x51 - 0x8];
    bool bRememberTab;                      // 0x51
};

// Scalar deleting destructor (compiler-made in the original): when the panel remembers its tab and the focus is
// inside its "Tabs" child, saves the current tab; runs the base destructor, then frees when bit 0 of the flags is set,
// through the sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140CB6940
void* sub_0000000140CB6940(Panel_140CB6940* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141794CF8;
    if (pThis->bRememberTab)
    {
        Tabs_140CB6940* pTabs = static_cast<Tabs_140CB6940*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(pThis)), "Tabs")));
        if (pTabs)
        {
            Node_140CB6940* pFocus = sub_0000000140668440();
            for (Node_140CB6940* pNode = pTabs->GetFocusNode(); pNode; pNode = pNode->pParent)
            {
                if (pNode == pFocus)
                {
                    g_0000000141EAB000 = pTabs->nCurrentTab;
                    break;
                }
            }
        }
    }
    reinterpret_cast<Widget_14066E3D0*>(pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CB6940*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x9D8);
    }
    return pThis;
}
