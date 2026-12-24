extern "C" __declspec(noreturn) void abort();
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct Callable_000000014151F6C0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140089EF0(void* pObject);   // 0x0000000140089EF0

struct Function_000000014151F6C0
{
    unsigned long long nWord;
    unsigned long long aStorage[5];

    ~Function_000000014151F6C0()
    {
        Callable_000000014151F6C0* pTarget = (nWord & 1) ? (Callable_000000014151F6C0*)(nWord & ~1ull) : (Callable_000000014151F6C0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

extern Function_000000014151F6C0 g_0000000141E832A8;   // 0x0000000141E832A8
extern char g_0000000141E83280[];   // 0x0000000141E83280
extern void* g_0000000141E83278;   // 0x0000000141E83278
extern char g_0000000141E83250[];   // 0x0000000141E83250
extern void* g_0000000141E83230;   // 0x0000000141E83230
extern void* volatile g_0000000141E83238;   // 0x0000000141E83238

// Tears down a static worker at exit: its callback, two members, then aborts if the thread is still
// attached and waits for the busy word to clear.
// 0x000000014151F6C0
void sub_000000014151F6C0()
{
    g_0000000141E832A8.~Function_000000014151F6C0();
    sub_0000000140089EF0(g_0000000141E83280);
    g_0000000141E83278 = nullptr;
    sub_0000000140089EF0(g_0000000141E83250);
    if (g_0000000141E83230)
        abort();
    while (g_0000000141E83238)
        _mm_pause();
}
