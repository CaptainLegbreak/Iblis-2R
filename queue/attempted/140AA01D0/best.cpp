// iblis: eh:s
// iblis: tls:exe
extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);
static __declspec(thread) int g_nLastError;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Span_140AA06B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    Span_140AA06B0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    Span_140AA06B0(const Span_140AA06B0& o) : pData(o.pData), nSize(o.nSize) {}
};
struct Archive_140AAF7D0;
struct Resolver_140AA01D0
{
    virtual void Slot0();
    virtual Archive_140AAF7D0* Open(Span_140AA06B0 tName);   // +0x08
};
struct Result_140AA06B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
    char a18[0xB8 - 0x18];
    Resolver_140AA01D0* pResolver;          // 0xB8
    int nFound;                             // 0xC0
    void* pC8;                              // 0xC8

    Result_140AA06B0(const Span_140AA06B0& tText, int);
    Result_140AA06B0(const Span_140AA06B0& tText);
    ~Result_140AA06B0() noexcept(false)
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    Span_140AA06B0 Text() const { return Span_140AA06B0(pData, nSize); }
};
Result_140AA06B0 sub_0000000140AA0BC0(const Span_140AA06B0& tText);   // 0x0000000140AA0BC0
struct StringView_140AA0350;
Archive_140AAF7D0* sub_0000000140AA0350(const StringView_140AA0350* pName);   // 0x0000000140AA0350
inline Archive_140AAF7D0* OpenFile(const Span_140AA06B0& tName) { return sub_0000000140AA0350((const StringView_140AA0350*)&tName); }

struct Watcher_140AA01D0
{
    virtual void Slot0();
    virtual void Opened(Archive_140AAF7D0* const& pArchive);   // +0x08
};
// The one who hears of each opened archive: kept in place, or, when the lowest bit is set, somewhere else.
struct WatcherSlot_140AA01D0
{
    union
    {
        unsigned long long nBits;           // 0x00
        char aPlace[0x20];
    };

    bool IsElsewhere() const { return (nBits & 1) != 0; }
    Watcher_140AA01D0* Get()
    {
        if (IsElsewhere())
            return (Watcher_140AA01D0*)(nBits & ~1ull);
        return (Watcher_140AA01D0*)aPlace;
    }
    void Notify(Archive_140AAF7D0* p) { Get()->Opened(p); }
};
struct Storage_14075E9C0;
extern Storage_14075E9C0* g_0000000141D64398;   // 0x0000000141D64398

inline void SetError(unsigned long n)
{
    g_nLastError = n;
    SetLastError(n);
}

// Opens an archive by name, through the resolver that knows the name or else as a file, and tells the watcher about it.
// 0x0000000140AA01D0
Archive_140AAF7D0* sub_0000000140AA01D0(const Span_140AA06B0& tName)
{
    const Result_140AA06B0 tPath = sub_0000000140AA0BC0(Span_140AA06B0(tName));
    Archive_140AAF7D0* pArchive = nullptr;
    switch (tPath.nFound)
    {
    case 1:
        if (!tPath.pResolver)
        {
            SetError(0x57);
            return nullptr;
        }
        pArchive = tPath.pResolver->Open(tPath.Text());
        break;
    case 2:
        pArchive = OpenFile(tPath.Text());
        break;
    }
    WatcherSlot_140AA01D0& tSlot = *(WatcherSlot_140AA01D0*)g_0000000141D64398;
    if (tSlot.Get() && pArchive)
        tSlot.Notify(pArchive);
    return pArchive;
}
