#include <atomic>
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct Resource_14090D6F0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4

    void Release();   // 0x000000014090D6F0
};
struct ResourceRef_1409540F0
{
    Resource_14090D6F0* p;

    ResourceRef_1409540F0(const ResourceRef_1409540F0& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
    ~ResourceRef_1409540F0()
    {
        if (p)
            p->Release();
    }
};

void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs releases the item passed in rcx
struct Owner_1409540F0
{
    char unk0x00[0xC8];
    std::atomic<unsigned char> nState;      // 0xC8
};
struct OwnerRef_1409540F0
{
    Owner_1409540F0* p;

    OwnerRef_1409540F0(const OwnerRef_1409540F0& tOther);
    ~OwnerRef_1409540F0()
    {
        if (p)
            sub_000000014091C340(p);
    }
};
void sub_000000014091B800(Owner_1409540F0* pOwner, ResourceRef_1409540F0 tResource, int nArg2, int nArg3);   // 0x000000014091B800

inline void Load_1409540F0(Owner_1409540F0* pOwner, ResourceRef_1409540F0 tResource)
{
    unsigned char nExpected = 0;
    for (;;)
    {
        if (pOwner->nState.compare_exchange_weak(nExpected, 3))
        {
            sub_000000014091B800(pOwner, tResource, 0, 0);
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
// 0x00000001409540F0
bool sub_00000001409540F0(OwnerRef_1409540F0 tOwner, ResourceRef_1409540F0 tResource)
{
    Owner_1409540F0* pOwner = tOwner.p;
    Load_1409540F0(pOwner, tResource);
    return true;
}
