import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib,i4,i5
def gen():
    V='140F227C0'
    T='''typedef Ref_@ Ref_0000000140F17E50;
struct Handle_0000000140F23F80
{
    void* pOwner;                           // 0x00
    void* pRegistry;                        // 0x08
};
void sub_0000000140F23F80(Handle_0000000140F23F80* pThis);   // 0x0000000140F23F80
struct Value_140F23EF0;
Value_140F23EF0* sub_0000000140F23EF0(Value_140F23EF0* pThis, const Value_140F23EF0* pOther);   // 0x0000000140F23EF0

@TAG@
struct Handle_0000000140F240B0
{
    Ref_@ tObject;                  // 0x00
    void* pRegistry;                        // 0x08
    Handle_0000000140F240B0();
};
struct Registry_0000000140F17E50
{
    Handle_0000000140F240B0 sub_0000000140F240B0(const Ref_0000000140F17E50& tSource, Tag_@ tTag, void* pArg);   // 0x0000000140F240B0
    // iblis: differs the third argument is an empty tag: the original sets no register for it
};
struct Context_@
{
    virtual void v00();
    virtual Registry_0000000140F17E50* Registry();   // 0x08
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
struct Event_1408D2B50;
struct Delegate_1408D2B50;
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50
void sub_0000000140F22E40();   // 0x0000000140F22E40

struct Loaded_@
{
    char unk0x00[0x48];
    int tListeners[1];                      // 0x48
};
struct Options_@
{
    bool b0;                                // 0x00
    bool b1;                                // 0x01
};
struct Panel_@
{
    char unk0x000[0x40];
    Context_@* pContext;            // 0x040
    char unk0x048[0x1E8 - 0x48];
    Ref_@ tName;                    // 0x1E8
    char unk0x1F0[0x218 - 0x1F0];
    Handle_0000000140F23F80 tOwner;         // 0x218
};

// Loads what the panel's name stands for and listens to it. Tells whether there is anything.
// 0x0000000140F227C0
bool sub_0000000140F227C0(Panel_@* pPanel, bool bAgain)
{
    if (pPanel->tOwner.pOwner)
    {
        if (!bAgain)
            return pPanel->tOwner.pOwner != nullptr;
        Loaded_@* pOwner = static_cast<Loaded_@*>(pPanel->tOwner.pOwner);
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F22E40;
        tDelegate.pObject = sub_00000001402DCFB0(pPanel);
        sub_00000001408D2A70(pOwner->tListeners, &tDelegate);
    }
    if (HasText_@(pPanel->tName.Name()))
    {
        Registry_0000000140F17E50* pRegistry = pPanel->pContext->Registry();
        Options_@ tOptions = { false, true };
        @LOAD@
        if (pPanel->tOwner.pOwner)
        {
            Loaded_@* pOwner = static_cast<Loaded_@*>(pPanel->tOwner.pOwner);
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140F22E40;
            tDelegate.pObject = sub_00000001402DCFB0(pPanel);
            sub_00000001408D2B50(reinterpret_cast<Event_1408D2B50*>(pOwner->tListeners), reinterpret_cast<const Delegate_1408D2B50*>(&tDelegate));
        }
    }
    else
        sub_0000000140F23F80(&pPanel->tOwner);
    return pPanel->tOwner.pOwner != nullptr;
}
'''
    TG=['struct Tag_@ {};','struct Tag_@ { __forceinline Tag_@() {} };']
    L=['''sub_0000000140F23EF0(reinterpret_cast<Value_140F23EF0*>(&pPanel->tOwner),
            reinterpret_cast<const Value_140F23EF0*>(&(const Handle_0000000140F240B0&)pRegistry->sub_0000000140F240B0(pPanel->tName, Tag_@(), &tOptions)));''']
    L.append(L[0].replace('Tag_@()','tTag').replace('sub_0000000140F23EF0(','Tag_@ tTag;\n        sub_0000000140F23EF0(',1))
    for bh,(gi,g),(li,l),d in itertools.product((0,1),enumerate(TG),enumerate(L),(0,1)):
        s=i5.two(i4.base(V,bh,True),V)
        if d: s=s.replace(i5.OLDD,i5.NEWD)
        yield '%d%d%d%d'%(bh,gi,li,d),(s+T.replace('@TAG@',g).replace('@LOAD@',l)).replace('@',V)
