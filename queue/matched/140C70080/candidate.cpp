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
bool sub_00000001402DCD20(int nValue);   // 0x00000001402DCD20

// A small-buffer callable holding a plain function: the thunk's vtable sits in the tagged slot, the function after it.
struct Thunk_140C70C80
{
    const void* pVtbl;                      // 0x00
    bool (*pfnTarget)(int);                 // 0x08
};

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

struct Entry_14005CC40;
struct Array_14005CC40
{
    Entry_14005CC40* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct Lines_140C4DD00 : Array_14005CC40
{
    Lines_140C4DD00() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140C4DD00() { sub_000000014005CC40(this); }
};

struct TextList_140656720;
struct List_140656720;
void sub_0000000140656720(List_140656720* pThis, const TextList_140656720* pLines);   // 0x0000000140656720
struct Screen_1406562A0;
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

struct SourceRef_140C4DD00
{
    void* pSource;                      // 0x00

    void sub_0000000140C94960(Lines_140C4DD00* pLines, bool* pMode);   // 0x0000000140C94960
};

void sub_0000000140605FC0();   // 0x0000000140605FC0
struct Widget;
struct Panel_140C62290;
void sub_0000000140C62290(Panel_140C62290* pThis);   // 0x0000000140C62290

struct Panel_140C70080
{
    char pad000[0x1A8];
    SourceRef_140C4DD00* pSource;       // 0x1A8
    List_140656720* pList;              // 0x1B0
    char* pOwner;                       // 0x1B8
};

// Panel opening: posts a callable running 0x1402DCD20 to the owner's queue at +0x9F8, refreshes the panel,
// then reloads the list from the source.
// 0x0000000140C70080
void sub_0000000140C70080(Panel_140C70080* pPanel)
{
    sub_0000000140605FC0();
    if (pPanel->pOwner)
    {
        Function_140C70C80 tFunction(sub_00000001402DCD20);
        sub_00000001404A1050((Storage_14006E5A0*)(pPanel->pOwner + 0x9F8), (const Storage_14006E5A0*)&tFunction);
    }
    sub_0000000140C62290((Panel_140C62290*)((Widget*)pPanel));
    if (pPanel->pList && pPanel->pSource)
    {
        Lines_140C4DD00 tLines;
        bool bMode = false;
        pPanel->pSource->sub_0000000140C94960(&tLines, &bMode);
        sub_0000000140656720(pPanel->pList, reinterpret_cast<TextList_140656720*>(&tLines));
        sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pPanel->pList), 0);
    }
}
