typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

struct Source_140770410
{
    char pad0[0x10];
    long long nBase;                        // 0x10
};

// A read position in a source.
struct Cursor_140770410
{
    Source_140770410* pSource;              // 0x00
    long long nStart;                       // 0x08
    int nMode;                              // 0x10
    long long nPosition;                    // 0x18
    long long nMark;                        // 0x20
    long long nLimit;                       // 0x28
    long long n30;                          // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C

    Cursor_140770410(Source_140770410* pSource_, int nMode_, long long nStart_)
        : pSource(pSource_), nStart(nStart_), nMode(nMode_), nPosition(nStart_), nMark(-1), nLimit(-1), n30(0), n38(0), n3C(-1)
    {
    }
};

// Opens a cursor nOffset bytes past the source's base; null for no source or a negative offset.
// 0x0000000140770410
Cursor_140770410* sub_0000000140770410(Source_140770410* pSource, int nMode, long long nOffset)
{
    if (!pSource || nOffset < 0)
        return nullptr;
    long long nStart = pSource->nBase + nOffset;
    void* pMemory = GetAllocator()->Allocate(sizeof(Cursor_140770410), 0x10);
    return pMemory ? new (pMemory) Cursor_140770410(pSource, nMode, nStart) : nullptr;
}
