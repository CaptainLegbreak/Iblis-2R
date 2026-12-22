#include <windows.h>

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Callable_141112BD0
{
    virtual void Destroy(bool bFree) = 0;
    virtual void Invoke() = 0;
};

struct Function_141112BD0
{
    unsigned long long nWord;
    unsigned long long aCapture[4];

    Callable_141112BD0* Target()
    {
        return (*(unsigned char*)this & 1) ? (Callable_141112BD0*)(nWord & ~1ull) : (Callable_141112BD0*)this;
    }
    void operator()() { Target()->Invoke(); }
};

struct Vector_141118CD0
{
    Function_141112BD0* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_0000000141118CD0(Vector_141118CD0* pVector);   // 0x0000000141118CD0
void sub_0000000141119EE0(Vector_141118CD0* pLeft, Vector_141118CD0* pRight);   // 0x0000000141119EE0

struct Queue_141112BD0
{
    unsigned char pad000[0x3B8];
    SRWLOCK tLock;                          // 0x3B8
    Vector_141118CD0 vecPending;            // 0x3C0
    Vector_141118CD0 vecRunning;            // 0x3D8

    void Run();
};
void sub_00000001411129A0(Queue_141112BD0* pQueue);   // 0x00000001411129A0

// Swaps the pending callables out under the lock, calls each one, clears them and goes on with the update.
// 0x0000000141112BD0
void Queue_141112BD0::Run()
{
    AcquireSRWLockExclusive(&tLock);
    sub_0000000141119EE0(&vecRunning, &vecPending);
    ReleaseSRWLockExclusive(&tLock);

    Function_141112BD0* pEnd = vecRunning.pData + vecRunning.nSize;
    for (Function_141112BD0* p = vecRunning.pData; p != pEnd; ++p)
        (*p)();
    sub_0000000141118CD0(&vecRunning);
    sub_00000001411129A0(this);
}
