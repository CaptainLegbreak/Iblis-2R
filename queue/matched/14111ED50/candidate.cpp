// iblis: std:c++17
struct Record_14111ED50
{
    char aUnk00[0x08];
    int nId;                                // 0x08
};

struct Owner_14111ED50
{
    char aUnk000[0x148];
    Record_14111ED50* pRecord;              // 0x148
};

struct Parent_14111ED50
{
    char aUnk00[0xB8];
    Owner_14111ED50* pOwner;                // 0xB8
};

struct Object_14111ED50
{
    void* pVtbl;
    Parent_14111ED50* pParent;              // 0x08
};

class Target_14111ED50
{
public:
    virtual Target_14111ED50* Resolve();
};

class Registry_14111ED50
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual Target_14111ED50* Find(int nId);   // +0x10
};

struct EventSink;

struct EventSinkHolder
{
    EventSink* pSink;
};

extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
void sub_000000014114DC20(Target_14111ED50* pTarget, const unsigned long long* pKey);   // 0x000000014114DC20
// iblis: differs called here on this unit's own target type and the plain 64-bit key

// 0x000000014111ED50
void sub_000000014111ED50(Object_14111ED50* pThis)
{
    auto value = pThis->pParent->pOwner->pRecord->nId;
    Target_14111ED50* pTarget = reinterpret_cast<Registry_14111ED50*>(g_0000000141EBC5B8.pSink)->Find(value);
    if (pTarget)
    {
        Target_14111ED50* pResolved = pTarget->Resolve();
        if (pResolved)
        {
            unsigned long long nKey = 0x2362BECDC0000001ull;
            sub_000000014114DC20(pResolved, &nKey);
        }
    }
}
