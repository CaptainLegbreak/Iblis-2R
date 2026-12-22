// iblis: eh:sc
// Ends the reader at 0x88, then runs the base destructor.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Reader_140B233E0
{
    IAllocator* pAllocator;                 // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    char unk0x80[4];
    int nSize;                              // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94
};
void sub_0000000140BC7C80(Reader_140B233E0* pReader);   // 0x0000000140BC7C80
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141776A20[];   // 0x0000000141776A20
struct Object_140B233E0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x80];
    Reader_140B233E0 tReader;             // 0x88
};
void sub_0000000140B23EB0(Object_140B233E0* pObject) noexcept;   // 0x0000000140B23EB0
// iblis: differs this unit's own view of the object

// 0x0000000140B233E0
void sub_0000000140B233E0(Object_140B233E0* pObject) noexcept
{
    pObject->pVtbl = g_0000000141776A20;
    Reader_140B233E0* pReader = &pObject->tReader;
    pReader->n94 = 0;
    sub_0000000140BC7C80(pReader);
    if (pReader->pData)
    {
        pReader->pAllocator->Free(pReader->pData);
        pReader->pData = nullptr;
    }
    pReader->nSize = 0;
    sub_0000000140B23EB0(pObject);
}
