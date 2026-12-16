extern "C" __declspec(noreturn) void abort();
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct Callable_00000001415ADDB0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014009A5F0(void* pObject);   // 0x000000014009A5F0

struct Function_00000001415ADDB0
{
    unsigned long long nWord;
    unsigned long long aStorage[5];

    ~Function_00000001415ADDB0()
    {
        Callable_00000001415ADDB0* pTarget = (nWord & 1) ? (Callable_00000001415ADDB0*)(nWord & ~1ull) : (Callable_00000001415ADDB0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern Function_00000001415ADDB0 g_0000000141F72548;   // 0x0000000141F72548
extern char g_0000000141F72520[];   // 0x0000000141F72520
extern void* g_0000000141F72518;   // 0x0000000141F72518
extern char g_0000000141F724F0[];   // 0x0000000141F724F0
extern void* g_0000000141F724D0;   // 0x0000000141F724D0
extern void* volatile g_0000000141F724D8;   // 0x0000000141F724D8

// Tears down a static worker at exit: its callback, two members, then aborts if the thread is still
// attached and waits for the busy word to clear.
// 0x00000001415ADDB0
void sub_00000001415ADDB0()
{
    g_0000000141F72548.~Function_00000001415ADDB0();
    sub_000000014009A5F0(g_0000000141F72520);
    g_0000000141F72518 = nullptr;
    sub_000000014009A5F0(g_0000000141F724F0);
    if (g_0000000141F724D0)
        abort();
    while (g_0000000141F724D8)
        _mm_pause();
}
