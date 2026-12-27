struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
void sub_0000000140B4DDE0(sub_0000000140B4D810_Object* pPool, void* pItem);   // 0x0000000140B4DDE0
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Key_140AD39E0
{
    unsigned long long aWords[2];
};

struct Data_140AD3880
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

struct Store_140AD39E0;
struct Container_140AD39E0;
typedef void (*ReadDone_140AD3880)(void* pUser, int nError);

// One asynchronous read, kept in the container's pool until it is done.
struct Read_140AD3880
{
    Container_140AD39E0* pOwner;            // 0x00
    Key_140AD39E0 tKey;                     // 0x08
    unsigned long long nSize;               // 0x18
    ReadDone_140AD3880 pfnDone;             // 0x20
    void* pUser;                            // 0x28
};

// The pool and the lock around it.
struct ReadPool_140AD3880
{
    char aPool[0x98];                       // 0x00
    _RTL_SRWLOCK tLock;                     // 0x98

    Read_140AD3880* Alloc()
    {
        AcquireSRWLockExclusive(&tLock);
        Read_140AD3880* pRead = (Read_140AD3880*)sub_0000000140B4DC60((sub_0000000140B4D810_Object*)aPool);
        ReleaseSRWLockExclusive(&tLock);
        return pRead;
    }
    void Free(Read_140AD3880* pRead)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140B4DDE0((sub_0000000140B4D810_Object*)aPool, pRead);
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Container_140AD39E0
{
    char aUnk00[0x10];
    ReadPool_140AD3880 tReads;              // 0x10
    char aUnkB0[0x20];
    Store_140AD39E0* pStore;                // 0xD0
};

int sub_0000000140AE4750(Store_140AD39E0* pStore, Key_140AD39E0* pKey, Data_140AD3880* pData, void* pInfo, void** ppHandle,
                         void* pfnDone, void* pUser, int nFlags);   // 0x0000000140AE4750

// Starts an asynchronous read of a file in the dynamic container by its 16-byte key. *pbMissing is set when the
// container doesn't hold it; returns the error mapped to its category.
// 0x0000000140AD3880
unsigned char sub_0000000140AD3880(Container_140AD39E0* pThis, const Key_140AD39E0* pKey, void* pInfo, void* pData, unsigned int nSize,
                                   ReadDone_140AD3880 pfnDone, void* pUser, bool* pbMissing)
{
    *pbMissing = false;
    int nError = 0;
    Read_140AD3880* pRead = pThis->tReads.Alloc();
    pRead->pOwner = pThis;
    pRead->tKey = *pKey;
    pRead->nSize = nSize;
    pRead->pfnDone = pfnDone;
    pRead->pUser = pUser;

    Key_140AD39E0 tKey = *pKey;
    Data_140AD3880 tData = { pData, nSize };
    void* pHandle;
    nError = sub_0000000140AE4750(pThis->pStore, &tKey, &tData, pInfo, &pHandle, 0, pRead, 1);
    if (!pHandle)
    {
        pThis->tReads.Free(pRead);
        if (nError == 0)
            pfnDone(pUser, 0);
    }
    *pbMissing = nError == 21;
    return sub_0000000140AB7BF0(nError);
}
