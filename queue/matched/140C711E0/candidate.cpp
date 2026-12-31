#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

// A shared object's reference counts.
struct __declspec(novtable) RefCount_140C711E0
{
    RefCount_140C711E0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct EnumType_0000000140122310;
struct Object_140C721E0;
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject);   // 0x0000000140C721E0
// Owns the panel's selection.
struct SelectionPtr_140C711E0
{
    Object_140C721E0* p;                    // 0x00

    SelectionPtr_140C711E0() : p(nullptr) {}
    ~SelectionPtr_140C711E0()
    {
        if (p)
            sub_0000000140C721E0(nullptr, p);
    }
    Object_140C721E0* Release()
    {
        Object_140C721E0* const pOld = p;
        p = nullptr;
        return pOld;
    }
    void Reset(Object_140C721E0* pNew)
    {
        Object_140C721E0* const pOld = p;
        p = pNew;
        if (pOld)
            sub_0000000140C721E0(nullptr, pOld);
    }
    SelectionPtr_140C711E0& operator=(SelectionPtr_140C711E0&& t)
    {
        Reset(t.Release());
        return *this;
    }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0() : pData(aBuffer), nLength(0), nCapacity(0x800000000000000Full) { *pData = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Label_140C711E0
{
    char pad000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nText;               // 0x560
};
struct Scroll_140C711E0
{
    char pad000[0x118];
    int nPosition;                          // 0x118
    bool bHasPosition;                      // 0x11C

};
struct Widget
{
    char pad000[0x178];
    Scroll_140C711E0* pOwner;                       // 0x178
};
struct Focus_140C711E0
{
    char pad000[0x188];
    Widget* pFocused;                       // 0x188
};
struct UI
{
    char pad000[0xD0];
    Focus_140C711E0* group;                        // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Panel_140C71E40;
Widget* sub_0000000140C71E40(Panel_140C71E40* pThis);   // 0x0000000140C71E40

struct SharedState_140C711E0;
struct Panel_140C711E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();   // +0x58

    char pad008[0x50 - 0x08];
    bool bKeepsState;                       // 0x50
    char pad051[0x168 - 0x51];
    SelectionPtr_140C711E0 pDetails;                // 0x168
    char pad170[0x3E8 - 0x170];
    Label_140C711E0* pLabel;                        // 0x3E8

    SharedState_140C711E0 sub_0000000140C711E0();
};

// What every panel's kept state starts with.
struct __declspec(novtable) StateBase_140C711E0
{
    explicit __forceinline StateBase_140C711E0(EnumType_0000000140122310* p) : pType(p), nScroll(-1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    EnumType_0000000140122310* pType;       // 0x08
    SelectionPtr_140C711E0 tSelection;              // 0x10
    int nScroll;                       // 0x18
};
// What a panel shows, kept while it is rebuilt.
struct State_140C711E0 : StateBase_140C711E0   // vtable 0x00000001416ABCF0
{
    explicit __forceinline State_140C711E0(Panel_140C711E0* pPanel);
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C72150

    String_1400357E0 tText;                 // 0x20
};
__forceinline State_140C711E0::State_140C711E0(Panel_140C711E0* pPanel) : StateBase_140C711E0(pPanel->GetType())
{
    if (pPanel->pDetails.p)
    {
        tSelection = static_cast<SelectionPtr_140C711E0&&>(pPanel->pDetails);
        Widget* const pWidget = sub_0000000140C71E40(reinterpret_cast<Panel_140C71E40*>(pPanel));
        if (pWidget)
        {
            const Scroll_140C711E0* const pScroll = pWidget->pOwner;
            if (pScroll && g_0000000141E076A8->group->pFocused == pWidget)
                nScroll = pScroll->bHasPosition ? pScroll->nPosition : -1;
        }
        if (pPanel->pLabel)
            tText.assign(pPanel->pLabel->pText, pPanel->pLabel->nText);
    }
}
struct Block_140C711E0 : RefCount_140C711E0   // vtable 0x0000000141645AF8
{
    explicit __forceinline Block_140C711E0(Panel_140C711E0* pPanel) : tState(pPanel) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    State_140C711E0 tState;                         // 0x10
};
struct Ref_140C711E0
{
    State_140C711E0* pObject;                       // 0x00
    RefCount_140C711E0* pRep;                       // 0x08

    Ref_140C711E0(State_140C711E0* p, RefCount_140C711E0* r) : pObject(p), pRep(r) {}
};
// The kept state, or nothing.
struct SharedState_140C711E0
{
    char aValue[0x10];                      // 0x00, a Ref_140C711E0
    bool bHasValue;                         // 0x10

    SharedState_140C711E0() : bHasValue(false) {}
    SharedState_140C711E0(State_140C711E0* p, RefCount_140C711E0* r) : bHasValue(true) { new (aValue) Ref_140C711E0(p, r); }
    ~SharedState_140C711E0() {}
};

// Keeps what the panel shows, when it is asked to.
// 0x0000000140C711E0
SharedState_140C711E0 Panel_140C711E0::sub_0000000140C711E0()
{
    if (bKeepsState)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Block_140C711E0), 16);
        Block_140C711E0* const pBlock = pMemory ? new (pMemory) Block_140C711E0(this) : nullptr;
        return SharedState_140C711E0(&pBlock->tState, pBlock);
    }
    return SharedState_140C711E0();
}
