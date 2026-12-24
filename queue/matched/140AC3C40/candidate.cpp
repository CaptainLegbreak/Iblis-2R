extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Adapter_140AB5FD0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
extern void* g_000000014168A150[];   // 0x000000014168A150

struct Allocator_140AC3C40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Array_140AA13F0;
void sub_0000000140AA13F0(Array_140AA13F0* pArray) noexcept;   // 0x0000000140AA13F0

struct File_140AC3C40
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
// 0x0000000140AC3C40
void sub_0000000140AC3C40(File_140AC3C40* pThis)
{
    sub_0000000140AA13F0((Array_140AA13F0*)pThis->aMember);
    if (pThis->hFile != (void*)-1)
    {
        CloseHandle(pThis->hFile);
        pThis->hFile = (void*)-1;
    }
    if (!(*(const unsigned char*)&pThis->nTaggedAllocator & 1))
        ((Allocator_140AC3C40*)(pThis->nTaggedAllocator & ~1ull))->Free(pThis->pBuffer);
    pThis->pVtbl = (const char*)g_000000014168A150;
    Adapter_140AB5FD0* pRegistry = sub_0000000140AB5FD0();
    pRegistry->pfnAlloc(pRegistry->pContext, pThis, 0, 0, false, 0, 0);
}
