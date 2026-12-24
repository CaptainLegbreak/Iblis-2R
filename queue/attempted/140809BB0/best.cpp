#include <atomic>
#include <utility>

struct sub_00000001409198E0Strc
{
    char unk000[0x120];
    void* pBuffer;                          // 0x120
    char unk128[0x134 - 0x128];
    std::atomic<int> nRefCount;             // 0x134
};
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

// Counted reference to a cached resource.
struct Handle_140809BB0
{
    sub_00000001409198E0Strc* p;            // 0x00

    Handle_140809BB0() : p(nullptr) {}
    Handle_140809BB0(const Handle_140809BB0& t)  : p(t.p)
    {
        if (p)
            ++p->nRefCount;
        
    }
    void AddRef() { if (p) ++p->nRefCount; }
    Handle_140809BB0(Handle_140809BB0&& t) : p(t.p) { t.p = nullptr; }
    Handle_140809BB0& operator=(Handle_140809BB0&& t) { Handle_140809BB0 o(std::move(t)); std::swap(p, o.p); return *this; }
    ~Handle_140809BB0()
    {
        if (p)
            sub_00000001409198E0(p);
    }
};

struct Desc_140809BB0
{
    long long a000[17];                     // 0x00
    void* p088;                             // 0x88
    void* p090;                             // 0x90
    long long a098[12];                     // 0x98
};

struct Source_140809BB0
{
    char unk000[0x88];
    void* p088;                             // 0x88
    char unk090[0xD0 - 0x90];
    void* p0D0;                             // 0xD0
};

struct Cache_1409199F0
{
    Handle_140809BB0 sub_00000001409199F0(const Desc_140809BB0& tDesc, const Source_140809BB0* pSource, void* pContext);   // 0x00000001409199F0
};

struct Owner_140809BB0
{
    char unk00000[0x2DB8];
    void* pContext;                         // 0x2DB8
    char unk02DC0[0x15F08 - 0x2DC0];
    Cache_1409199F0 tCache;                 // 0x15F08

    Handle_140809BB0 sub_0000000140809BB0(const Desc_140809BB0& tDesc, const Source_140809BB0* pSource);
};

// Looks the resource up with two fields of the description taken from the source; null when it has no buffer yet.
// 0x0000000140809BB0
Handle_140809BB0 Owner_140809BB0::sub_0000000140809BB0(const Desc_140809BB0& tDesc, const Source_140809BB0* pSource)
{
    Desc_140809BB0 tCopy = tDesc;
    tCopy.p088 = pSource->p088;
    tCopy.p090 = pSource->p0D0;
    Handle_140809BB0 tFound(std::move(tCache.sub_00000001409199F0(tCopy, pSource, pContext)));
    return tFound.p->pBuffer ? Handle_140809BB0(static_cast<const Handle_140809BB0&>(tFound)) : Handle_140809BB0();
}
