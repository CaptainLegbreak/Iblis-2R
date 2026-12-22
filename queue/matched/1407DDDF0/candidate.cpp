// Destructor body: clears the member at +0x20 (0x1407DDEB0), destroys each owned object in the pointer list at
// +0xA8 (0x1407E2B60), frees the list's buffer through the default allocator, then runs the member destructors
// (the object at +0x90 back to its base vtable, the +0x20 member's 0x1407DDEB0).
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417556A0[];   // 0x00000001417556A0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
struct Owner_1407E2B60;
Owner_1407E2B60* sub_00000001407E2B60(Owner_1407E2B60* pThis);   // 0x00000001407E2B60
struct Member_1407DDEB0;
void sub_00000001407DDEB0(Member_1407DDEB0* pMember);   // 0x00000001407DDEB0

struct Object_1407DDDF0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x20 - 0x08];
    unsigned char aMember[0x90 - 0x20];     // 0x20
    const void* pMemberVtbl;                // 0x90
    char pad98[0xA8 - 0x98];
    struct List
    {
        Owner_1407E2B60** ppBegin;          // 0xA8
        Owner_1407E2B60** ppEnd;            // 0xB0
        Owner_1407E2B60** begin() { return ppBegin; }
        Owner_1407E2B60** end() { return ppEnd; }
    } tOwned;
};

// 0x00000001407DDDF0
void sub_00000001407DDDF0(Object_1407DDDF0* pObject)
{
    pObject->pVtbl = g_00000001417556A0;
    sub_00000001407DDEB0((Member_1407DDEB0*)pObject->aMember);
    Owner_1407E2B60** pp = pObject->tOwned.ppBegin;
    Owner_1407E2B60** ppEnd = pObject->tOwned.ppEnd;
    while (pp != ppEnd)
    {
        Owner_1407E2B60* pOwned = *pp++;
        if (pOwned)
            sub_00000001407E2B60(pOwned);
    }
    Owner_1407E2B60** ppBegin = pObject->tOwned.ppBegin;
    IAllocator* pAllocator = GetAllocator();
    if (ppBegin)
        pAllocator->Free(ppBegin);
    pObject->pMemberVtbl = g_000000014171B3F0;
    sub_00000001407DDEB0((Member_1407DDEB0*)pObject->aMember);
}
