// 0x000000014016E960  releases the shared handle of every entry in the global table


#include <intrin.h>

struct RefCount_14016E960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

struct Handle_140C2B730
{
    void* pObject;
    RefCount_14016E960* pRef;

    void Reset()
    {
        RefCount_14016E960* pOld = pRef;
        pObject = nullptr;
        pRef = nullptr;
        if (pOld && _InterlockedDecrement(&pOld->nUses) == 0)
        {
            pOld->Destroy();
            if (_InterlockedDecrement(&pOld->nWeaks) == 0)
                pOld->DeleteThis();
        }
    }
};

#pragma pack(push, 4)
struct Entry_00000001418FCA70
{
    Handle_140C2B730 tHandle;
    int aUnknown[9];
};
#pragma pack(pop)

void sub_000000014016F840();   // 0x000000014016F840
void sub_00000001405DCB20(Handle_140C2B730* pHandle);   // 0x00000001405DCB20

extern Entry_00000001418FCA70* g_00000001418FCA70;   // 0x00000001418FCA70
extern unsigned long long g_00000001418FCA78;   // 0x00000001418FCA78
extern int g_0000000141DEBE7C;   // 0x0000000141DEBE7C

// 0x000000014016E960
void sub_000000014016E960()
{
    if (!g_0000000141DEBE7C)
        return;

    sub_000000014016F840();
    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Entry_00000001418FCA70* pEntry = &g_00000001418FCA70[i];
        sub_00000001405DCB20(&pEntry->tHandle);
        pEntry->tHandle.Reset();
    }
    g_0000000141DEBE7C = 0;
}
