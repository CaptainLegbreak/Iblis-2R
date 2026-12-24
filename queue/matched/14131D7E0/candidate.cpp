// Calls sub_000000014131B2F0 with kind 10, the argument's two words and a callable capturing the owner's context.
struct Callable_000000014131D7E0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_000000014131D7E0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    char aStorage[0x18];
    Function_000000014131D7E0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    ~Function_000000014131D7E0()
    {
        Callable_000000014131D7E0* pTarget = (nWord & 1) ? (Callable_000000014131D7E0*)(nWord & ~1ull) : (Callable_000000014131D7E0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Context_000000014131D7E0
{
    char pad00[0x90];
    void* pTarget;   // 0x90
};

struct Owner_000000014131D7E0
{
    void* p00;
    Context_000000014131D7E0* pContext;   // 0x08
};

struct Words_000000014131D7E0
{
    void* p00;
    void* p08;
};

void sub_000000014131B2F0(void* pTarget, char nKind, void* p0, void* p1, Function_000000014131D7E0* pCallback);   // 0x000000014131B2F0
extern void* g_0000000141716190[];   // 0x0000000141716190

// 0x000000014131D7E0
void sub_000000014131D7E0(Owner_000000014131D7E0* pOwner, Words_000000014131D7E0* pWords)
{
    Context_000000014131D7E0* pContext = pOwner->pContext;
    void* pTarget = pContext->pTarget;
    Function_000000014131D7E0 tCallback(g_0000000141716190, (unsigned long long)pContext);
    sub_000000014131B2F0(pTarget, 10, pWords->p00, pWords->p08, &tCallback);
}
