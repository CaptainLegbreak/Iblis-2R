// iblis: tls:exe
// Takes the object's lock and marks this thread as holding it.

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" unsigned long _tls_index;   // 0x00000001435B44C8

__declspec(thread) bool tbHoldingLock;

struct Lockable
{
    unsigned char pad0[0x10];
    void* hLock;
};

// 0x0000000140B30E20
void sub_0000000140B30E20(Lockable* pObject)
{
    AcquireSRWLockExclusive(&pObject->hLock);
    tbHoldingLock = true;
}
