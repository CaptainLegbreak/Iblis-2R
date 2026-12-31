#include <atomic>

struct RefObject_140E666C0
{
    virtual void Slot0();
    virtual void Destroy();
    std::atomic<int> nRefs;                 // 0x08
};

// A counted reference.
struct RefPtr_140E666C0
{
    RefObject_140E666C0* pObject;           // 0x00

    RefPtr_140E666C0() : pObject(nullptr) {}
    RefPtr_140E666C0(const RefPtr_140E666C0& t) : pObject(t.pObject)
    {
        if (pObject)
            pObject->nRefs++;
    }
    RefPtr_140E666C0(RefPtr_140E666C0&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    const RefPtr_140E666C0& Same() const { return *this; }
    ~RefPtr_140E666C0()
    {
        RefObject_140E666C0* const p = pObject;
        if (p && p->nRefs-- == 1)
            p->Destroy();
    }
};

// LTCG dropped the first argument of the search; what it was is not known, so it is null here.
struct Table_140E666C0
{
    RefPtr_140E666C0 sub_0000000140E686A0(void* pUnused, char* pKey, void* pExtra);   // 0x0000000140E686A0
};
struct Owner_140E666C0
{
    char pad00[0x30];
    Table_140E666C0 tTable;                 // 0x30

    bool sub_0000000140E66870(void* pFirst, void* pSecond);   // 0x0000000140E66870
    RefPtr_140E666C0 sub_0000000140E666C0(void* pFirst, void* pSecond, void* pExtra);
};

struct Renderer_140E579D0;
extern Renderer_140E579D0* g_0000000141D1F6C8;   // 0x0000000141D1F6C8

// Looks the entry up in the owner's table after 0x140E66870 has checked the arguments; empty when it refuses them.
// 0x0000000140E666C0
RefPtr_140E666C0 Owner_140E666C0::sub_0000000140E666C0(void* pFirst, void* pSecond, void* pExtra)
{
    if (!sub_0000000140E66870(pFirst, pSecond))
        return RefPtr_140E666C0();
    RefPtr_140E666C0 tResult(tTable.sub_0000000140E686A0(nullptr, (char*)g_0000000141D1F6C8 + 0xB2A0, pExtra).Same());
    return tResult;
}
