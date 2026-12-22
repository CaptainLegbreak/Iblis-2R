struct Hooks_140B40DC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};
Hooks_140B40DC0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
// iblis: differs callers use the adapter through its allocator interface (Free at slot 4, pfnAlloc and pContext at 0x08/0x10)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_00000001417780B0[];   // 0x00000001417780B0

struct Owner_0000000140B2E550;
struct Object_0000000140B2E550
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140B2E550* pOwner;     // 0x08
    char unk0x10[0x50];
    Object_0000000140B2E550(Owner_0000000140B2E550* pOwnerIn);   // 0x0000000140B2E550
};

struct Element_140B3C250;
struct IAllocator_140B3C250;
struct Array_140B3C250
{
    IAllocator_140B3C250* pAllocator;       // 0x00
    Element_140B3C250* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140B3C250(Array_140B3C250* pArray, unsigned int nMinCapacity);   // 0x0000000140B3C250

struct Rec140B1B2E0
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};
Rec140B1B2E0* sub_0000000140B1B2E0(Rec140B1B2E0* pRec, void* pOwner);   // 0x0000000140B1B2E0

struct Reader_140B2E5D0
{
    bool Read(const char* pSource, unsigned int nLength);   // 0x0000000140B2E5D0
};

struct Tail_140B3B8A0
{
    void* p00;
    int n08;
    void* p10;
    int n18;
    void* p20;
    int n28;
    void* p30;
    Tail_140B3B8A0() : p00(nullptr), n08(0), p10(nullptr), n18(0), p20(nullptr), n28(0), p30(nullptr) {}
};

struct Items_140B3B8A0 : Array_140B3C250
{
    Items_140B3B8A0(Owner_0000000140B2E550* pOwnerIn)
    {
        pAllocator = (IAllocator_140B3C250*)pOwnerIn;
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140B3C250(this, 0);
    }
};

struct Recs_140B3B8A0 : Rec140B1B2E0
{
    Recs_140B3B8A0(Owner_0000000140B2E550* pOwnerIn) { sub_0000000140B1B2E0(this, pOwnerIn); }
};

struct DocBase_140B3B8A0 : Object_0000000140B2E550
{
    DocBase_140B3B8A0(Owner_0000000140B2E550* pOwnerIn) : Object_0000000140B2E550(pOwnerIn) { pVtbl = g_00000001417780B0; }
};

struct Doc_140B3B8A0 : DocBase_140B3B8A0
{
    Items_140B3B8A0 tArray;     // 0x60
    Recs_140B3B8A0 tRec;        // 0x78
    Tail_140B3B8A0 tTail;       // 0x90
    Doc_140B3B8A0(Owner_0000000140B2E550* pOwnerIn) : DocBase_140B3B8A0(pOwnerIn), tArray(pOwnerIn), tRec(pOwnerIn)
    {
    }
};

struct Destroy_140B3B8A0
{
    virtual void Destroy(int nFlags);
};

// Builds the document on the shared allocator and reads the text into it; on a read failure it is destroyed and freed.
// 0x0000000140B3B8A0
Tail_140B3B8A0* sub_0000000140B3B8A0(const char* pSource, unsigned int nLength)
{
    Owner_0000000140B2E550* pOwner = (Owner_0000000140B2E550*)sub_0000000140B2F0D0();
    Hooks_140B40DC0* pHooks = sub_0000000140B2F0D0();
    Doc_140B3B8A0* pDoc = (Doc_140B3B8A0*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Doc_140B3B8A0), 8, true, g_00000001415F6C40, 0);
    pDoc->Doc_140B3B8A0::Doc_140B3B8A0(pOwner);
    Tail_140B3B8A0* pResult = &pDoc->tTail;
    if (!reinterpret_cast<Reader_140B2E5D0*>(pDoc)->Read(pSource, nLength))
    {
        Hooks_140B40DC0* pFree = sub_0000000140B2F0D0();
        reinterpret_cast<Destroy_140B3B8A0*>(pDoc)->Destroy(0);
        pFree->Free(pDoc);
        pResult = nullptr;
    }
    return pResult;
}
