// iblis: std:c++17
struct Record_14109A620
{
    char aUnk00[0x08];
    int nId;                                // 0x08
};

struct Owner_14109A620
{
    char aUnk000[0x148];
    Record_14109A620* pRecord;              // 0x148
};

struct Parent_14109A620
{
    char aUnk00[0xB8];
    Owner_14109A620* pOwner;                // 0xB8
};

struct Object_14109A620
{
    void* pVtbl;
    Parent_14109A620* pParent;              // 0x08
};

class Target_14109A620
{
public:
    virtual Target_14109A620* Resolve();
};

class Registry_14109A620
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual Target_14109A620* Find(int nId);   // +0x10
};

struct EventSink;

struct EventSinkHolder
{
    EventSink* pSink;
};

extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
void sub_00000001410C95E0(Target_14109A620* pTarget, const unsigned long long* pKey);   // 0x00000001410C95E0
// iblis: differs called here on this unit's own target type and the plain 64-bit key

// 0x000000014109A620
void sub_000000014109A620(Object_14109A620* pThis)
{
    auto value = pThis->pParent->pOwner->pRecord->nId;
    Target_14109A620* pTarget = reinterpret_cast<Registry_14109A620*>(g_0000000141DCD1E8.pSink)->Find(value);
    if (pTarget)
    {
        Target_14109A620* pResolved = pTarget->Resolve();
        if (pResolved)
        {
            unsigned long long nKey = 0x2362BECDC0000001ull;
            sub_00000001410C95E0(pResolved, &nKey);
        }
    }
}
