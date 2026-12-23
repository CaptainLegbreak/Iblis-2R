extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Adapter_140B2F040
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
extern void* g_0000000141777478[];   // 0x0000000141777478

struct Allocator_140B3DC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Array_140B1B2C0;
void sub_0000000140B1B2C0(Array_140B1B2C0* pArray) noexcept;   // 0x0000000140B1B2C0

struct File_140B3DC00
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x48 - 0x08];
    unsigned long long nTaggedAllocator;    // 0x48
    void* pBuffer;                          // 0x50
    char unk0x58[0x98 - 0x58];
    void* hFile;                            // 0x98
    char aMember[8];                        // 0xA0
};

// Destroys the file object: its member at +0xA0, closes its handle, frees its buffer through the owning allocator unless the tag bit says it is borrowed, resets the vtable and gives the memory back through the registry.
// 0x0000000140B3DC00
void sub_0000000140B3DC00(File_140B3DC00* pThis)
{
    sub_0000000140B1B2C0((Array_140B1B2C0*)pThis->aMember);
    if (pThis->hFile != (void*)-1)
    {
        CloseHandle(pThis->hFile);
        pThis->hFile = (void*)-1;
    }
    if (!(*(const unsigned char*)&pThis->nTaggedAllocator & 1))
        ((Allocator_140B3DC00*)(pThis->nTaggedAllocator & ~1ull))->Free(pThis->pBuffer);
    pThis->pVtbl = (const char*)g_0000000141777478;
    Adapter_140B2F040* pRegistry = sub_0000000140B2F040();
    pRegistry->pfnAlloc(pRegistry->pContext, pThis, 0, 0, false, 0, 0);
}
