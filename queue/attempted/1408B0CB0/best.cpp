// iblis: std:c++17
// EnTT-style registry view over two components with a third: the three pools, and the smaller of the first two to iterate.
#include <initializer_list>
#include <algorithm>

struct Packed_1408B0CB0
{
    char unk0x00[0x20];
    unsigned int* pPackedBegin;   // 0x20
    unsigned int* pPackedEnd;     // 0x28
    unsigned long long Size() const { return pPackedEnd - pPackedBegin; }
};

struct Pool_1408B0CB0
{
    char unk0x00[0x20];
    Packed_1408B0CB0* pStorage;   // 0x20
};

struct Registry_1408B0CB0
{
    Pool_1408B0CB0* pPoolsBegin;  // 0x00
    Pool_1408B0CB0* pPoolsEnd;    // 0x08
};

struct View_1408B0CB0
{
    Packed_1408B0CB0* pFirst = nullptr;    // 0x00
    Packed_1408B0CB0* pSecond = nullptr;   // 0x08
    Packed_1408B0CB0* pThird = nullptr;    // 0x10
    Packed_1408B0CB0* pView = nullptr;     // 0x18

    View_1408B0CB0() = default;
    View_1408B0CB0(Packed_1408B0CB0* pA, Packed_1408B0CB0* pB, Packed_1408B0CB0* pC)
        : pFirst(pA), pSecond(pB), pThird(pC),
          pView(std::min({ pB, pA }, [](const Packed_1408B0CB0* a, const Packed_1408B0CB0* b) { return a->Size() < b->Size(); }))
    {
    }
};

int sub_00000001401B4200();   // 0x00000001401B4200
int sub_00000001405BA0B0();   // 0x00000001405BA0B0
int sub_00000001405BA770();   // 0x00000001405BA770

inline Packed_1408B0CB0* Find_1408B0CB0(Registry_1408B0CB0* pRegistry, unsigned int nType)
{
    if ((unsigned long long)nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        if (Packed_1408B0CB0* pStorage = pRegistry->pPoolsBegin[nType].pStorage)
            return pStorage;
    }
    return nullptr;
}

// 0x00000001408B0CB0
View_1408B0CB0 sub_00000001408B0CB0(Registry_1408B0CB0* pRegistry)
{
    Packed_1408B0CB0* pThird = Find_1408B0CB0(pRegistry, sub_00000001405BA770());
    Packed_1408B0CB0* pFirst = Find_1408B0CB0(pRegistry, sub_00000001401B4200());
    Packed_1408B0CB0* pSecond = Find_1408B0CB0(pRegistry, sub_00000001405BA0B0());
    if (pSecond && pFirst && pThird)
        return View_1408B0CB0(pFirst, pSecond, pThird);
    return View_1408B0CB0();
}
