// Refreshes every visible child (vtable slot 6), then, when the owner is set, posts a callable that runs
// 0x140753D80 to the owner's queue at +0x9F8 and clears the owner's pending pointer at +0x580.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Held_14005FCE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

extern void* g_000000014162E3E8[];   // 0x000000014162E3E8
bool sub_0000000140753D80(int nValue);   // 0x0000000140753D80

// A small-buffer callable holding a plain function: the thunk's vtable sits in the tagged slot, the function after it.
struct Thunk_140C70C80
{
    const void* pVtbl;                      // 0x00
    bool (*pfnTarget)(int);                 // 0x08
};

// A small-buffer callable (40 bytes of inline storage): here it holds a thunk for a plain function.
struct Function_140C70C80
{
    Tagged14005F1C0 tTagged;                // 0x00
    unsigned char aStorage[0x20];           // 0x08

    Function_140C70C80(bool (*pfn)(int))
    {
        Thunk_140C70C80* pThunk = (Thunk_140C70C80*)&tTagged;
        pThunk->pfnTarget = pfn;
        pThunk->pVtbl = g_000000014162E3E8;
    }
    ~Function_140C70C80()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_00000001404A1050(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom);   // 0x00000001404A1050

struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0

struct Child_140CD2080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();                 // +0x30
    char unk0x08[0x50 - 0x08];
    bool bVisible;                          // 0x50
};

struct Panel_140CD2080
{
    char unk0x000[0x58];
    Child_140CD2080** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x068[0x168 - 0x68];
    char* pOwner;                           // 0x168
};

// 0x0000000140CD2080
void sub_0000000140CD2080(Panel_140CD2080* pPanel)
{
    Child_140CD2080** ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Child_140CD2080** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Refresh();
    }
    sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel));
    Function_140C70C80 tFunction(sub_0000000140753D80);
    sub_00000001404A1050((Storage_14006E5A0*)(pPanel->pOwner + 0x9F8), (const Storage_14006E5A0*)&tFunction);
}
