#include <locale>
#include <new>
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

extern const char g_0000000141558D50[];   // 0x0000000141558D50

// std::codecvt<char, char, mbstate_t> as the toolset lays it out.
struct Facet_14130E480
{
    const void* pVtbl;                      // 0x00
    unsigned int _Myrefs;                   // 0x08

    __forceinline explicit Facet_14130E480(const std::_Locinfo&, size_t _Refs = 0)
    {
        _Myrefs = static_cast<unsigned int>(_Refs);
        pVtbl = g_0000000141558D50;
    }
};

// std::codecvt<char, char, mbstate_t>::_Getcat, written out because the game's operator new is inlined in it.
// 0x000000014130E480
unsigned long long sub_000000014130E480(const Facet_14130E480** _Ppf, const std::locale* _Ploc)
{
    if (_Ppf && !*_Ppf)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Facet_14130E480), 0x10);
        if (pMemory)
        {
            const std::_Locinfo tInfo(_Ploc->c_str());
            *_Ppf = new (pMemory) Facet_14130E480(tInfo);
        }
        else
            *_Ppf = nullptr;
    }
    return 2;
}
