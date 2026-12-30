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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct StringView_140AAF2F0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    StringView_140AAF2F0(const StringView_140AAF2F0& t) : pText(t.pText), nLength(t.nLength) {}
};

struct File_140AAF2F0
{
    virtual void Slot0();   // 0x0000000140AAF3B0
    char unk008[0x138 - 8];

    File_140AAF2F0(const StringView_140AAF2F0& tView, void* pValue);   // 0x0000000140AAF2F0
};
// A file of an archive: the archive's own handle for it.
struct ArchiveFile_140AA8B00 : File_140AAF2F0
{
    void Slot0() override;   // 0x0000000140AAF460
    void* hFile;                            // 0x138
    bool bUnknown140;                       // 0x140

    static void* operator new(unsigned long long nSize)
    {
        void* pMemory = GetAllocator()->Allocate(nSize, 0x10);
        if (!pMemory)
            return nullptr;
        return pMemory;
    }
    static void operator delete(void* pMemory, unsigned long long nSize);   // 0x00000001405462D0

    ArchiveFile_140AA8B00(StringView_140AAF2F0 tView, void* pOwner, void* h) : File_140AAF2F0(tView, pOwner), hFile(h), bUnknown140(false) {}
};

// It throws nothing: the original's unwind table has no state for the calls to it.
bool sub_0000000140AA7400(void* hArchive, const char* szName, unsigned int nFlags, void** phFile) noexcept;   // 0x0000000140AA7400

struct Archive_140AA8B00
{
    char unk000[0x88];
    void* hArchive;                         // 0x88

    // The archive's handle for a file, as it is asked for or else as one of the other kind.
    void* Find(const StringView_140AAF2F0* pName)
    {
        void* h = nullptr;
        sub_0000000140AA7400(hArchive, pName->pText, 0, &h);
        if (!h)
            sub_0000000140AA7400(hArchive, pName->pText, 0x10000, &h);
        return h;
    }
    ArchiveFile_140AA8B00* Open(const StringView_140AAF2F0* pName);
};

// Opens a file of the archive, first as it is asked for, then as one of the other kind; null when there is none.
// 0x0000000140AA8B00
ArchiveFile_140AA8B00* Archive_140AA8B00::Open(const StringView_140AAF2F0* pName)
{
    void* const hFile = Find(pName);
    if (!hFile)
        return nullptr;
    return new ArchiveFile_140AA8B00(*pName, this, hFile);
}
