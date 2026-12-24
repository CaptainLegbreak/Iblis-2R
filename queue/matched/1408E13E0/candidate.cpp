#include <atomic>
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct Resource_14089C0D0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4

    void Release();   // 0x000000014089C0D0
};
struct ResourceRef_1408E13E0
{
    Resource_14089C0D0* p;

    ResourceRef_1408E13E0(const ResourceRef_1408E13E0& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
    ~ResourceRef_1408E13E0()
    {
        if (p)
            p->Release();
    }
};

void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs releases the item passed in rcx
struct Owner_1408E13E0
{
    char unk0x00[0xC8];
    std::atomic<unsigned char> nState;      // 0xC8
};
struct OwnerRef_1408E13E0
{
    Owner_1408E13E0* p;

    OwnerRef_1408E13E0(const OwnerRef_1408E13E0& tOther);
    ~OwnerRef_1408E13E0()
    {
        if (p)
            Release(p);
    }
};
void sub_00000001408AA1F0(Owner_1408E13E0* pOwner, ResourceRef_1408E13E0 tResource, int nArg2, int nArg3);   // 0x00000001408AA1F0

inline void Load_1408E13E0(Owner_1408E13E0* pOwner, ResourceRef_1408E13E0 tResource)
{
    unsigned char nExpected = 0;
    for (;;)
    {
        if (pOwner->nState.compare_exchange_weak(nExpected, 3))
        {
            sub_00000001408AA1F0(pOwner, tResource, 0, 0);
            break;
        }
        if (nExpected >= 3)
        {
            while (pOwner->nState.load() != 4)
                Sleep(0);
            break;
        }
    }
}

// Loads the owner from the resource, or waits for the thread that already does. Always reports success.
// 0x00000001408E13E0
bool sub_00000001408E13E0(OwnerRef_1408E13E0 tOwner, ResourceRef_1408E13E0 tResource)
{
    Owner_1408E13E0* pOwner = tOwner.p;
    Load_1408E13E0(pOwner, tResource);
    return true;
}
