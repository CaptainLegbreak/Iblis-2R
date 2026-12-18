// 0x000000014189EDB0  destructor (D2R-only)
// Written as a plain function: the vtable (0x14203F5E0), the buffer at +0x18 deleted, the member at +0x08
// destroyed (0x141B09410), then the base destructor (0x141B07F60).

typedef unsigned long long size_t;

void operator delete(void* pMemory) noexcept;   // 0x00000001407E63C0
// iblis: differs called with only rcx set (no size): the unsized form, as other verified units declare it

struct Unk_14189EDB0
{
    const void* pVtable;                               // +0x00
    char tMember[0x10];                                // +0x08
    void* pBuffer;                                     // +0x18
};

extern const void* const g_000000014203F5E0;   // 0x000000014203F5E0

void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x000000014189EDB0
void sub_000000014189EDB0(Unk_14189EDB0* pThis)
{
    pThis->pVtable = &g_000000014203F5E0;
    operator delete(pThis->pBuffer);
    sub_0000000141B09410(pThis->tMember);
    sub_0000000141B07F60(pThis);
}
