struct _RTL_SRW0x128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x128* pLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

inline void Lock(_RTL_SRW0x128* p) { AcquireSRWLockExclusive(p); }
struct Guard
{
    _RTL_SRW0x128* pLock;
    explicit Guard(_RTL_SRW0x128* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard() { ReleaseSRWLockExclusive(pLock); }
};

struct List_140B36E40
{
    char aList[0x98];
    _RTL_SRW0x128 tLock;
    void Free(void* p)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140BC8180(aList, static_cast<char*>(p));
        ReleaseSRWLockExclusive(&tLock);
    }
};
struct Owner_140B36E40
{
    char aUnknown00[0xA10];
    List_140B36E40 tList;               // 0xA10
};

struct Object_140B36EA0
{
    virtual ~Object_140B36EA0();   // 0x0000000140B37140

    void* p08;
    Owner_140B36E40* pOwner;            // 0x10
};

// Destroys the object and gives its memory back to its owner's list, under the owner's lock.
// 0x0000000140B36E40
void sub_0000000140B36E40(Object_140B36EA0* pObject)
{
    pObject->Object_140B36EA0::~Object_140B36EA0();
    pObject->pOwner->tList.Free(pObject);
}
