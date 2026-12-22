typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Object_140B7F4D0
{
    char unk0x00[0x38];
    void (*pfnRelease)(void* pContext);    // 0x38
};

struct Entry_0000000140B7F540
{
    char unk0x00[0x10];
    Entry_0000000140B7F540* pNext;         // 0x10
};

struct Holder_0000000140B7F540
{
    char unk0x00[0x08];
    Object_140B7F4D0* pObject;             // 0x08
    Entry_0000000140B7F540* pEntries;      // 0x10
};

void sub_0000000140B7F4D0(Object_140B7F4D0* pThis);   // 0x0000000140B7F4D0
void sub_0000000140B7F610(Entry_0000000140B7F540* pEntry);   // 0x0000000140B7F610
// iblis: differs this unit's own view of the types; same registers and sizes

static inline void Unbind_0000000140B7F540(Holder_0000000140B7F540* pHolder)
{
    if (pHolder->pObject)
    {
        pHolder->pObject->pfnRelease = nullptr;
        sub_0000000140B7F4D0(pHolder->pObject);
    }
}

// Unbinds the held object, frees every entry, then frees the holder.
// 0x0000000140B7F540
void sub_0000000140B7F540(Holder_0000000140B7F540* pHolder)
{
    if (!pHolder)
        return;
    Unbind_0000000140B7F540(pHolder);
    if (pHolder->pObject)
    {
        Unbind_0000000140B7F540(pHolder);
        pHolder->pObject = nullptr;
    }
    while (pHolder->pEntries)
    {
        Entry_0000000140B7F540* pEntry = pHolder->pEntries;
        pHolder->pEntries = pEntry->pNext;
        sub_0000000140B7F610(pEntry);
        gpfn_0000000141997548(pEntry);
    }
    [&]() -> void
    {
        gpfn_0000000141997548(pHolder);
    }();
}
