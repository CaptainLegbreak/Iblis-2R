struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Object_141395510
{
    virtual ~Object_141395510();
};

struct Owner_141395510
{
    char pad0[0xB1];
    bool bReady;                            // 0xB1
    char padB2[0x190 - 0xB2];
    char* pBuffer;                          // 0x190
    unsigned long long nLength;             // 0x198
    char pad1A0[0x1B8 - 0x1A0];
    Object_141395510* pObject;              // 0x1B8
    char pad1C0[0x1C8 - 0x1C0];
    unsigned char aLock[0x28];              // 0x1C8 (critical section)
};

inline void Reset(Object_141395510*& pObject)
{
    Object_141395510* pOld = pObject;
    pObject = nullptr;
    if (pOld)
        delete pOld;
}

// Under the owner's lock: clears the text buffer and the ready flag, and destroys the attached object.
// 0x0000000141395510
void sub_0000000141395510(Owner_141395510* pOwner)
{
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pOwner->aLock));
    pOwner->bReady = false;
    pOwner->pBuffer[0] = 0;
    pOwner->nLength = 0;
    if (pOwner->pObject)
    {
        Reset(pOwner->pObject);
        Reset(pOwner->pObject);
    }
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pOwner->aLock));
}
