// Frees the buffer at +0x28 through the owner's allocator, closes the handle at +0x88, tears down the member at +0x50
// and closes the handle at +0x18 if it is open.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Allocator140AF0F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};

struct Owner140AF0F90
{
    Allocator140AF0F90* pAllocator;     // 0x00
};

struct Table_140AB9950
{
    char unk0x00[0x38];
};

void sub_0000000140AB9950(Table_140AB9950* pTable);   // 0x0000000140AB9950

struct Object140AF0F90
{
    Owner140AF0F90* pOwner;             // 0x00
    char unk0x08[0x10];                 // 0x08
    void* hHandle18;                    // 0x18
    char unk0x20[0x08];                 // 0x20
    void* pBegin;                       // 0x28
    void* pEnd;                         // 0x30
    void* pCapacity;                    // 0x38
    char unk0x40[0x10];                 // 0x40
    Table_140AB9950 tMember;            // 0x50
    void* hHandle88;                    // 0x88
};

// 0x0000000140AF0F90
void sub_0000000140AF0F90(Object140AF0F90* pThis)
{
    if (pThis->pBegin)
    {
        pThis->pOwner->pAllocator->Free(pThis->pBegin);
        pThis->pBegin = nullptr;
        pThis->pEnd = nullptr;
        pThis->pCapacity = nullptr;
    }

    CloseHandle(pThis->hHandle88);
    sub_0000000140AB9950(&pThis->tMember);

    if (pThis->hHandle18 != (void*)-1)
    {
        CloseHandle(pThis->hHandle18);
        pThis->hHandle18 = (void*)-1;
    }
}
