struct _RTL_SRW0x128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW0x128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW0x128* pLock);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

inline void Lock(_RTL_SRW0x128* p) { AcquireSRWLockExclusive(p); }
struct Guard
{
    _RTL_SRW0x128* pLock;
    explicit Guard(_RTL_SRW0x128* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard() { ReleaseSRWLockExclusive(pLock); }
};

struct List_140ABCE80
{
    char aList[0x98];
    _RTL_SRW0x128 tLock;
    void Free(void* p)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140B4DDE0(aList, static_cast<char*>(p));
        ReleaseSRWLockExclusive(&tLock);
    }
};
struct Owner_140ABCE80
{
    char aUnknown00[0xA10];
    List_140ABCE80 tList;               // 0xA10
};

struct Object_140ABCEE0
{
    virtual ~Object_140ABCEE0();   // 0x0000000140ABD180

    void* p08;
    Owner_140ABCE80* pOwner;            // 0x10
};

// Destroys the object and gives its memory back to its owner's list, under the owner's lock.
// 0x0000000140ABCE80
void sub_0000000140ABCE80(Object_140ABCEE0* pObject)
{
    pObject->Object_140ABCEE0::~Object_140ABCEE0();
    pObject->pOwner->tList.Free(pObject);
}
