struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Pool_140649150
{
    void sub_0000000140C11700();   // 0x0000000140C11700
    char pad00[0x70];
    RTL_SRWLOCK tLock;                      // 0x70
    char bDirty;                            // 0x78
};

struct sub_0000000140C867C0Entry;
sub_0000000140C867C0Entry* sub_0000000140649150(Pool_140649150* p);   // 0x0000000140649150
struct Message_1406D7370;
struct Owner_1406D7370;
Message_1406D7370* sub_00000001406D7370(Owner_1406D7370* pThis);   // 0x00000001406D7370
struct Message_1406D7430;
struct Owner_1406D7430;
Message_1406D7430* sub_00000001406D7430(Owner_1406D7430* pThis);   // 0x00000001406D7430
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
void sub_0000000140C1AD20(void* pState);   // 0x0000000140C1AD20

// 0x0000000140C0AD80
void sub_0000000140C0AD80(Pool_140649150* pOwner)
{
    void* pObject = ((void*)sub_0000000140649150(pOwner));
    sub_0000000140C1A2C0(((void*)sub_00000001406D7370((Owner_1406D7370*)pObject)));
    sub_0000000140C1AD20(((void*)sub_00000001406D7430((Owner_1406D7430*)pObject)));
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C11700();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
