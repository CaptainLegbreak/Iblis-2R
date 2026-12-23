// Refreshes every visible child (vtable slot 6), then, when the owner is set, posts a callable that runs
// 0x1407C4950 to the owner's queue at +0x9F8 and clears the owner's pending pointer at +0x580.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

extern void* g_000000014171A740[];   // 0x000000014171A740
bool sub_00000001407C4950(int nValue);   // 0x00000001407C4950

// A small-buffer callable holding a plain function: the thunk's vtable sits in the tagged slot, the function after it.
struct Thunk_140CF17B0
{
    const void* pVtbl;                      // 0x00
    bool (*pfnTarget)(int);                 // 0x08
};

// A small-buffer callable (40 bytes of inline storage): here it holds a thunk for a plain function.
struct Function_140CF17B0
{
    Tagged14005F1C0 tTagged;                // 0x00
    unsigned char aStorage[0x20];           // 0x08

    Function_140CF17B0(bool (*pfn)(int))
    {
        Thunk_140CF17B0* pThunk = (Thunk_140CF17B0*)&tTagged;
        pThunk->pfnTarget = pfn;
        pThunk->pVtbl = g_000000014171A740;
    }
    ~Function_140CF17B0()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001404EDE20(Storage_1400781C0* pTo, const Storage_1400781C0* pFrom);   // 0x00000001404EDE20

struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600

struct Child_140D562E0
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

struct Panel_140D562E0
{
    char unk0x000[0x58];
    Child_140D562E0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x068[0x168 - 0x68];
    char* pOwner;                           // 0x168
};

// 0x0000000140D562E0
void sub_0000000140D562E0(Panel_140D562E0* pPanel)
{
    Child_140D562E0** ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Child_140D562E0** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Refresh();
    }
    sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
    Function_140CF17B0 tFunction(sub_00000001407C4950);
    sub_00000001404EDE20((Storage_1400781C0*)(pPanel->pOwner + 0x9F8), (const Storage_1400781C0*)&tFunction);
}
