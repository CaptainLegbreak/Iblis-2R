struct Hooks_140AC6E00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs callers use the adapter through its allocator interface (Free at slot 4, pfnAlloc and pContext at 0x08/0x10)
extern const char g_000000014168ADF0[];   // 0x000000014168ADF0

struct Owner_0000000140AB4570;
struct Object_0000000140AB4570
{
    const void* pVtbl;                  // 0x00
    Owner_0000000140AB4570* pOwner;     // 0x08
    char unk0x10[0x50];
    Object_0000000140AB4570(Owner_0000000140AB4570* pOwnerIn);   // 0x0000000140AB4570
};

struct Element_140AC2290;
struct IAllocator_140AC2290;
struct Array_140AC2290
{
    IAllocator_140AC2290* pAllocator;       // 0x00
    Element_140AC2290* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140AC2290(Array_140AC2290* pArray, unsigned int nMinCapacity);   // 0x0000000140AC2290

struct Array_140AA1BC0
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};
Array_140AA1BC0* sub_0000000140AA1410(Array_140AA1BC0* pRec, void* pOwner);   // 0x0000000140AA1410

struct Reader_140AB45F0
{
    bool Read(const char* pSource, unsigned int nLength);   // 0x0000000140AB45F0
};

struct Tail_140AC18E0
{
    void* p00;
    int n08;
    void* p10;
    int n18;
    void* p20;
    int n28;
    void* p30;
    Tail_140AC18E0() : p00(nullptr), n08(0), p10(nullptr), n18(0), p20(nullptr), n28(0), p30(nullptr) {}
};

struct Items_140AC18E0 : Array_140AC2290
{
    Items_140AC18E0(Owner_0000000140AB4570* pOwnerIn)
    {
        pAllocator = (IAllocator_140AC2290*)pOwnerIn;
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140AC2290(this, 0);
    }
};

struct Recs_140AC18E0 : Array_140AA1BC0
{
    Recs_140AC18E0(Owner_0000000140AB4570* pOwnerIn) { sub_0000000140AA1410(this, pOwnerIn); }
};

struct DocBase_140AC18E0 : Object_0000000140AB4570
{
    DocBase_140AC18E0(Owner_0000000140AB4570* pOwnerIn) : Object_0000000140AB4570(pOwnerIn) { pVtbl = g_000000014168ADF0; }
};

struct Doc_140AC18E0 : DocBase_140AC18E0
{
    Items_140AC18E0 tArray;     // 0x60
    Recs_140AC18E0 tRec;        // 0x78
    Tail_140AC18E0 tTail;       // 0x90
    Doc_140AC18E0(Owner_0000000140AB4570* pOwnerIn) : DocBase_140AC18E0(pOwnerIn), tArray(pOwnerIn), tRec(pOwnerIn)
    {
    }
};

struct Destroy_140AC18E0
{
    virtual void Destroy(int nFlags);
};

// Builds the document on the shared allocator and reads the text into it; on a read failure it is destroyed and freed.
// 0x0000000140AC18E0
Tail_140AC18E0* sub_0000000140AC18E0(const char* pSource, unsigned int nLength)
{
    Owner_0000000140AB4570* pOwner = (Owner_0000000140AB4570*)sub_0000000140AB60C0();
    Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
    Doc_140AC18E0* pDoc = (Doc_140AC18E0*)pHooks->pfnAlloc(pHooks->pContext, 0, sizeof(Doc_140AC18E0), 8, true, "", 0);
    pDoc->Doc_140AC18E0::Doc_140AC18E0(pOwner);
    Tail_140AC18E0* pResult = &pDoc->tTail;
    if (!reinterpret_cast<Reader_140AB45F0*>(pDoc)->Read(pSource, nLength))
    {
        Hooks_140AC6E00* pFree = sub_0000000140AB60C0();
        reinterpret_cast<Destroy_140AC18E0*>(pDoc)->Destroy(0);
        pFree->Free(pDoc);
        pResult = nullptr;
    }
    return pResult;
}
