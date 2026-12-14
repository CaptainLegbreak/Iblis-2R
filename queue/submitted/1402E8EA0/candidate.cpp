// Frees the object's attached block (and its buffer) to the shared allocator, then returns the object to its pool
// under the pool's lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

struct Allocator_1402E8EA0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};

struct Block_1402E8EA0
{
    void* p00;
    void* pBuffer;                          // 0x08
};

struct Object_1402E8EA0
{
    char unk0x00[0x18];
    Block_1402E8EA0* pBlock;                // 0x18
};

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern char g_0000000141E15610[];   // 0x0000000141E15610
extern _RTL_SRWLOCK g_0000000141E156A8;   // 0x0000000141E156A8

// 0x00000001402E8EA0
void sub_00000001402E8EA0(Object_1402E8EA0* pObject)
{
    Block_1402E8EA0* pBlock = pObject->pBlock;
    if (pBlock)
    {
        sub_00000001407D0100();
        if (pBlock->pBuffer)
            reinterpret_cast<Allocator_1402E8EA0*>(g_0000000141D0B100)->Free(pBlock->pBuffer);
        sub_00000001407D0100();
        reinterpret_cast<Allocator_1402E8EA0*>(g_0000000141D0B100)->Free(pBlock);
    }
    AcquireSRWLockExclusive(&g_0000000141E156A8);
    sub_0000000140BC8180(g_0000000141E15610, (char*)pObject);
    ReleaseSRWLockExclusive(&g_0000000141E156A8);
}
