#include <atomic>

struct Resource_14094F860
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nUses;                 // 0xC4

    void Release();   // 0x000000014094F860
};
struct Resource_1408F7D90
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nUses;                 // 0xC4

    void Release();   // 0x00000001408F7D90
};

// A counted reference to a resource.
template<class T> struct Ref_1408F88A0
{
    T* p;                                   // 0x00

    Ref_1408F88A0() : p(nullptr) {}
    ~Ref_1408F88A0() { Reset(); }
    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
    Ref_1408F88A0& operator=(const Ref_1408F88A0& tOther)
    {
        T* const pOther = tOther.p;
        if (pOther != p)
        {
            if (p)
                p->Release();
            p = pOther;
            if (pOther)
                pOther->nUses.fetch_add(1);
        }
        return *this;
    }
};

struct Range_1408F88A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Range_1408F88A0() : p00(nullptr), p08(nullptr) {}
};

// A material's state: names' hashes, three counted references and their settings.
struct MaterialData_1408F88A0
{
    Range_1408F88A0 tRange;                 // 0x00
    Range_1408F88A0 tRange10;               // 0x10
    Range_1408F88A0 tRange20;               // 0x20
    int n30 = -1;                           // 0x30
    unsigned int nHash34 = 0x811C9DC5;      // 0x34: FNV-1a of nothing until set
    unsigned int nHash38 = 0x811C9DC5;      // 0x38
    unsigned int nHash3C = 0x811C9DC5;      // 0x3C
    Ref_1408F88A0<Resource_14094F860> tRef40;   // 0x40
    Ref_1408F88A0<Resource_14094F860> tRef48;   // 0x48
    Ref_1408F88A0<Resource_1408F7D90> tRef50;   // 0x50
    float f58 = 1.0f;                       // 0x58
    int n5C = 0;                            // 0x5C
    unsigned char b60 = 1;                  // 0x60
    unsigned char b61 = 0;                  // 0x61
    unsigned int nHash64 = 0x933B5BDE;      // 0x64
    unsigned char b68 = 0;                  // 0x68
    std::atomic<unsigned char> b69{ 1 };    // 0x69

    MaterialData_1408F88A0& operator=(MaterialData_1408F88A0&& tOther);
};
struct Material_1408F88A0 : MaterialData_1408F88A0
{
    Material_1408F88A0(Material_1408F88A0&& tOther);
};

MaterialData_1408F88A0& MaterialData_1408F88A0::operator=(MaterialData_1408F88A0&& tOther)
{
    tRange.p00 = tOther.tRange.p00;
    tRange.p08 = tOther.tRange.p08;
    tRef40 = tOther.tRef40;
    nHash38 = tOther.nHash38;
    tRef48 = tOther.tRef48;
    nHash34 = tOther.nHash34;
    tRef50 = tOther.tRef50;
    nHash3C = tOther.nHash3C;
    f58 = tOther.f58;
    n5C = tOther.n5C;
    b60 = tOther.b60;
    b61 = tOther.b61;
    nHash64 = tOther.nHash64;
    b68 = tOther.b68;
    b69 = tOther.b69.load();
    tOther.tRange.p00 = nullptr;
    tOther.tRange.p08 = nullptr;
    tOther.tRef40.Reset();
    tOther.tRef48.Reset();
    tOther.tRef50.Reset();
    return *this;
}

// 0x00000001408F88A0
Material_1408F88A0::Material_1408F88A0(Material_1408F88A0&& tOther)
{
    MaterialData_1408F88A0::operator=(static_cast<Material_1408F88A0&&>(tOther));
}
