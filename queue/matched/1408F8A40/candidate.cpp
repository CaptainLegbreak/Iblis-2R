#include <atomic>

struct Resource_14094F860
{
    char aUnk00[0xC4];
    std::atomic<int> nUses;                 // 0xC4

    void Release();                         // 0x000000014094F860
};
struct Resource_1408F7D90
{
    char aUnk00[0xC4];
    std::atomic<int> nUses;                 // 0xC4

    void Release();                         // 0x00000001408F7D90
};

// A counted pointer to a resource.
template<class T> struct Ref_1408F8A40
{
    T* p;                                   // 0x00

    Ref_1408F8A40& operator=(const Ref_1408F8A40& tOther)
    {
        T* pNew = tOther.p;
        if (pNew != p)
        {
            if (p)
                p->Release();
            p = pNew;
            if (p)
                p->nUses.fetch_add(1);
        }
        return *this;
    }
    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};

struct Material_1408F8A40
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char aUnk10[0x34 - 0x10];
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    Ref_1408F8A40<Resource_14094F860> tFirst;   // 0x40
    Ref_1408F8A40<Resource_14094F860> tSecond;  // 0x48
    Ref_1408F8A40<Resource_1408F7D90> tThird;   // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    unsigned char b60;                      // 0x60
    unsigned char b61;                      // 0x61
    int n64;                                // 0x64
    unsigned char b68;                      // 0x68
    std::atomic<unsigned char> b69;         // 0x69

    Material_1408F8A40& operator=(Material_1408F8A40&& tOther);
};

// Takes over another one's values and resources and leaves it empty.
// 0x00000001408F8A40
Material_1408F8A40& Material_1408F8A40::operator=(Material_1408F8A40&& tOther)
{
    if (this != &tOther)
    {
        p00 = tOther.p00;
        p08 = tOther.p08;
        tFirst = tOther.tFirst;
        n38 = tOther.n38;
        tSecond = tOther.tSecond;
        n34 = tOther.n34;
        tThird = tOther.tThird;
        n3C = tOther.n3C;
        n58 = tOther.n58;
        n5C = tOther.n5C;
        b60 = tOther.b60;
        b61 = tOther.b61;
        n64 = tOther.n64;
        b68 = tOther.b68;
        b69 = tOther.b69.load();
        tOther.p00 = nullptr;
        tOther.p08 = nullptr;
        tOther.tFirst.Reset();
        tOther.tSecond.Reset();
        tOther.tThird.Reset();
    }
    return *this;
}
