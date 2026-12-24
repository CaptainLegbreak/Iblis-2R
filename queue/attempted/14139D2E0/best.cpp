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

extern const char g_00000001415E6D50[];   // 0x00000001415E6D50

// std::codecvt<char, char, mbstate_t> as the toolset lays it out.
struct Facet_14139D2E0
{
    const void* pVtbl;                      // 0x00
    unsigned int _Myrefs;                   // 0x08

    __forceinline explicit Facet_14139D2E0(const std::_Locinfo&, size_t _Refs = 0)
    {
        _Myrefs = static_cast<unsigned int>(_Refs);
        pVtbl = g_00000001415E6D50;
    }
};

// std::codecvt<char, char, mbstate_t>::_Getcat, written out because the game's operator new is inlined in it.
// 0x000000014139D2E0
unsigned long long sub_000000014139D2E0(const Facet_14139D2E0** _Ppf, const std::locale* _Ploc)
{
    if (_Ppf && !*_Ppf)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Facet_14139D2E0), 0x10);
        if (pMemory)
        {
            const std::_Locinfo tInfo(_Ploc->c_str());
            *_Ppf = new (pMemory) Facet_14139D2E0(tInfo);
        }
        else
            *_Ppf = nullptr;
    }
    return 2;
}
