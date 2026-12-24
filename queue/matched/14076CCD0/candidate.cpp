// Destructor body: clears the member at +0x20 (0x14076CD90), destroys each owned object in the pointer list at
// +0xA8 (0x140771A40), frees the list's buffer through the default allocator, then runs the member destructors
// (the object at +0x90 back to its base vtable, the +0x20 member's 0x14076CD90).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141668588[];   // 0x0000000141668588
extern char g_000000014162FB10[];   // 0x000000014162FB10
struct Owner_140771A40;
Owner_140771A40* sub_0000000140771A40(Owner_140771A40* pThis);   // 0x0000000140771A40
struct Member_14076CD90;
void sub_000000014076CD90(Member_14076CD90* pMember);   // 0x000000014076CD90

struct Object_14076CCD0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x20 - 0x08];
    unsigned char aMember[0x90 - 0x20];     // 0x20
    const void* pMemberVtbl;                // 0x90
    char pad98[0xA8 - 0x98];
    struct List
    {
        Owner_140771A40** ppBegin;          // 0xA8
        Owner_140771A40** ppEnd;            // 0xB0
        Owner_140771A40** begin() { return ppBegin; }
        Owner_140771A40** end() { return ppEnd; }
    } tOwned;
};

// 0x000000014076CCD0
void sub_000000014076CCD0(Object_14076CCD0* pObject)
{
    pObject->pVtbl = g_0000000141668588;
    sub_000000014076CD90((Member_14076CD90*)pObject->aMember);
    Owner_140771A40** pp = pObject->tOwned.ppBegin;
    Owner_140771A40** ppEnd = pObject->tOwned.ppEnd;
    while (pp != ppEnd)
    {
        Owner_140771A40* pOwned = *pp++;
        if (pOwned)
            sub_0000000140771A40(pOwned);
    }
    Owner_140771A40** ppBegin = pObject->tOwned.ppBegin;
    IAllocator* pAllocator = GetAllocator();
    if (ppBegin)
        pAllocator->Free(ppBegin);
    pObject->pMemberVtbl = g_000000014162FB10;
    sub_000000014076CD90((Member_14076CD90*)pObject->aMember);
}
