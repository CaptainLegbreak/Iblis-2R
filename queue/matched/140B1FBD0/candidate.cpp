// iblis: eh:sc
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
void operator delete(void* pMemory) noexcept;   // 0x00000001405B4DA0

// operator new, inlined here as everywhere.
inline void* __cdecl operator new(unsigned long long nSize)
{
    return GetAllocator()->Allocate(nSize, 0x10);
}

struct OpenRequest_140B28910
{
    const char* pszPath;                    // 0x00
    unsigned long dwDesiredAccess;          // 0x08
    unsigned long dwShareMode;              // 0x0C
    unsigned long dwCreationDisposition;    // 0x10
    unsigned long dwFlagsAndAttributes;     // 0x14
};
void* sub_0000000140B28910(const OpenRequest_140B28910* pRequest);   // 0x0000000140B28910

struct Stream_140B1FBD0
{
    void** pVtbl;                           // 0x00
};

struct UnbufferedStream_140B1FBD0 : Stream_140B1FBD0
{
    char unk0x08[0x258];

    UnbufferedStream_140B1FBD0(void* hFile, const OpenRequest_140B28910* pRequest);   // 0x0000000140B28D50
};

struct FileStream_140B289B0;
FileStream_140B289B0* sub_0000000140B289B0(FileStream_140B289B0* pThis, void* hFile);   // 0x0000000140B289B0
// iblis: differs its third parameter only names the home slot it uses as a local; callers pass two

// Opens the file and wraps the handle: a request without system buffering gets the stream that reads whole sectors.
// 0x0000000140B1FBD0
Stream_140B1FBD0* sub_0000000140B1FBD0(const OpenRequest_140B28910* pRequest)
{
    if (pRequest->dwFlagsAndAttributes & 0x20000000)
    {
        void* hFile = sub_0000000140B28910(pRequest);
        return hFile == (void*)-1 ? nullptr : new UnbufferedStream_140B1FBD0(hFile, pRequest);
    }
    void* hFile = sub_0000000140B28910(pRequest);
    if (hFile == (void*)-1)
        return nullptr;
    void* pMemory = operator new(0x28);
    return pMemory == nullptr ? nullptr : (Stream_140B1FBD0*)sub_0000000140B289B0((FileStream_140B289B0*)pMemory, hFile);
}
