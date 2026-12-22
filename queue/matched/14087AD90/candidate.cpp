#include <atomic>
#include <utility>

struct sub_000000014098C480Strc
{
    char unk000[0x120];
    void* pBuffer;                          // 0x120
    char unk128[0x134 - 0x128];
    std::atomic<int> nRefCount;             // 0x134
};
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

// Counted reference to a cached resource.
struct Handle_14087AD90
{
    sub_000000014098C480Strc* p;            // 0x00

    Handle_14087AD90() : p(nullptr) {}
    Handle_14087AD90(const Handle_14087AD90& t)  : p(t.p)
    {
        if (p)
            ++p->nRefCount;
        
    }
    void AddRef() { if (p) ++p->nRefCount; }
    Handle_14087AD90(Handle_14087AD90&& t) : p(t.p) { t.p = nullptr; }
    Handle_14087AD90& operator=(Handle_14087AD90&& t) { Handle_14087AD90 o(std::move(t)); std::swap(p, o.p); return *this; }
    ~Handle_14087AD90()
    {
        if (p)
            sub_000000014098C480(p);
    }
};

struct Desc_14087AD90
{
    long long a000[17];                     // 0x00
    void* p088;                             // 0x88
    void* p090;                             // 0x90
    long long a098[12];                     // 0x98
};

struct Source_14087AD90
{
    char unk000[0x88];
    void* p088;                             // 0x88
    char unk090[0xD0 - 0x90];
    void* p0D0;                             // 0xD0
};

struct Cache_14098C590
{
    Handle_14087AD90 sub_000000014098C590(const Desc_14087AD90& tDesc, const Source_14087AD90* pSource, void* pContext);   // 0x000000014098C590
};

struct Owner_14087AD90
{
    char unk00000[0x2DB8];
    void* pContext;                         // 0x2DB8
    char unk02DC0[0x15F08 - 0x2DC0];
    Cache_14098C590 tCache;                 // 0x15F08

    Handle_14087AD90 sub_000000014087AD90(const Desc_14087AD90& tDesc, const Source_14087AD90* pSource);
};

// Looks the resource up with two fields of the description taken from the source; null when it has no buffer yet.
// 0x000000014087AD90
Handle_14087AD90 Owner_14087AD90::sub_000000014087AD90(const Desc_14087AD90& tDesc, const Source_14087AD90* pSource)
{
    Desc_14087AD90 tCopy = tDesc;
    tCopy.p088 = pSource->p088;
    tCopy.p090 = pSource->p0D0;
    Handle_14087AD90 tFound(std::move(tCache.sub_000000014098C590(tCopy, pSource, pContext)));
    return tFound.p->pBuffer ? Handle_14087AD90(static_cast<const Handle_14087AD90&>(tFound)) : Handle_14087AD90();
}
