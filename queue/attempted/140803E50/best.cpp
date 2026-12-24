// 0x0000000140803E50  tears down a session's loaded resources: frees two owned objects and drops two shared handles
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140803E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_140803E50
{
    void* pObject;                  // 0x00
    RefCount_140803E50* pRefCount;  // 0x08

    void Reset()
    {
        RefCount_140803E50* pCount = pRefCount;
        pObject = nullptr;
        pRefCount = nullptr;
        if (pCount)
            pCount->Decref();
    }
};

void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

struct Owner_99CB80
{
    void sub_0000000140929F40(void* pContext);   // 0x0000000140929F40
};
struct Object_88BA30;
Object_88BA30* sub_000000014081A630(Object_88BA30* p, unsigned int nFlags);   // 0x000000014081A630

struct Loader_140803E50
{
    void* p;
    void Reset()
    {
        if (p)
            sub_00000001407DBB70(p);
        p = nullptr;
    }
};
struct Session_140803E50
{
    char pad0000[0x2DB8];
    char* pGame;                            // 0x2DB8
    char pad2DC0[0x1267A0 - 0x2DC0];
    Loader_140803E50 tLoader;               // 0x1267A0
    Owner_99CB80* pResources;               // 0x1267A8
    char pad1267B0[0x20];
    SharedPtr_140803E50 tFirst;             // 0x1267D0
    SharedPtr_140803E50 tSecond;            // 0x1267E0
};

// 0x0000000140803E50
void sub_0000000140803E50(Session_140803E50* pSession)
{
    pSession->tLoader.Reset();
    pSession->pResources->sub_0000000140929F40(pSession->pGame + 0x348);
    Owner_99CB80* pResources = pSession->pResources;
    pSession->pResources = nullptr;
    if (pResources)
        sub_000000014081A630((Object_88BA30*)pResources, 1);
    pSession->tFirst.Reset();
    pSession->tSecond.Reset();
}
