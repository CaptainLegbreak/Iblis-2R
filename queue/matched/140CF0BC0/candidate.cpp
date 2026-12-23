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
bool sub_0000000140326210(int nValue);   // 0x0000000140326210

// A small-buffer callable holding a plain function: the thunk's vtable sits in the tagged slot, the function after it.
struct Thunk_140CF17B0
{
    const void* pVtbl;                      // 0x00
    bool (*pfnTarget)(int);                 // 0x08
};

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

struct Entry_14005CC30;
struct Array_14005CC30
{
    Entry_14005CC30* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Lines_140CC8F10 : Array_14005CC30
{
    Lines_140CC8F10() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140CC8F10() { sub_000000014005CC30(this); }
};

struct TextList_1406C6000;
struct List_1406C6000;
void sub_00000001406C6000(List_1406C6000* pThis, const TextList_1406C6000* pLines);   // 0x00000001406C6000
struct Screen_1406C5B80;
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

struct SourceRef_140CC8F10
{
    void* pSource;                      // 0x00

    void sub_0000000140D173A0(Lines_140CC8F10* pLines, bool* pMode);   // 0x0000000140D173A0
};

void sub_0000000140675870();   // 0x0000000140675870
struct Widget;
struct Panel_140CE2C50;
void sub_0000000140CE2C50(Panel_140CE2C50* pThis);   // 0x0000000140CE2C50

struct Panel_140CF0BC0
{
    char pad000[0x1A8];
    SourceRef_140CC8F10* pSource;       // 0x1A8
    List_1406C6000* pList;              // 0x1B0
    char* pOwner;                       // 0x1B8
};

// Panel opening: posts a callable running 0x140326210 to the owner's queue at +0x9F8, refreshes the panel,
// then reloads the list from the source.
// 0x0000000140CF0BC0
void sub_0000000140CF0BC0(Panel_140CF0BC0* pPanel)
{
    sub_0000000140675870();
    if (pPanel->pOwner)
    {
        Function_140CF17B0 tFunction(sub_0000000140326210);
        sub_00000001404EDE20((Storage_1400781C0*)(pPanel->pOwner + 0x9F8), (const Storage_1400781C0*)&tFunction);
    }
    sub_0000000140CE2C50((Panel_140CE2C50*)((Widget*)pPanel));
    if (pPanel->pList && pPanel->pSource)
    {
        Lines_140CC8F10 tLines;
        bool bMode = false;
        pPanel->pSource->sub_0000000140D173A0(&tLines, &bMode);
        sub_00000001406C6000(pPanel->pList, reinterpret_cast<TextList_1406C6000*>(&tLines));
        sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pPanel->pList), 0);
    }
}
