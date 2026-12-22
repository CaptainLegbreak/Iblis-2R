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
void sub_000000014066E3D0(void* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object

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
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
Node_140CB6940* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs returns the focused node
extern int g_0000000141EAB000;   // 0x0000000141EAB000
extern bool g_0000000141EAB004;   // 0x0000000141EAB004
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
        Tabs_140CB6940* pTabs = static_cast<Tabs_140CB6940*>(sub_0000000140667550(reinterpret_cast<D2Object140D33A80Strc*>(pThis), "Tabs"));
        if (pTabs)
        {
            Node_140CB6940* pFocus = sub_0000000140668440();
            for (Node_140CB6940* pNode = pTabs->GetFocusNode(); pNode; pNode = pNode->pParent)
            {
                if (pNode == pFocus)
                {
                    g_0000000141EAB000 = pTabs->nCurrentTab;
                    if (!g_0000000141EAB004)
                        *static_cast<volatile bool*>(&g_0000000141EAB004) = true;
                    break;
                }
            }
        }
    }
    sub_000000014066E3D0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CB6940*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x9D8);
    }
    return pThis;
}
