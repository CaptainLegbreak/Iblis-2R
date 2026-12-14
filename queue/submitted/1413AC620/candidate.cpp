// Calls sub_00000001413AA030 with kind 10, the argument's two words and a callable capturing the owner's context.
struct Callable_00000001413AC620
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_00000001413AC620
{
    unsigned long long nWord;
    unsigned long long nCapture;
    char aStorage[0x18];
    Function_00000001413AC620(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    ~Function_00000001413AC620()
    {
        Callable_00000001413AC620* pTarget = (nWord & 1) ? (Callable_00000001413AC620*)(nWord & ~1ull) : (Callable_00000001413AC620*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Context_00000001413AC620
{
    char pad00[0x90];
    void* pTarget;   // 0x90
};

struct Owner_00000001413AC620
{
    void* p00;
    Context_00000001413AC620* pContext;   // 0x08
};

struct Words_00000001413AC620
{
    void* p00;
    void* p08;
};

void sub_00000001413AA030(void* pTarget, char nKind, void* p0, void* p1, Function_00000001413AC620* pCallback);   // 0x00000001413AA030
extern void* g_0000000141803260[];   // 0x0000000141803260

// 0x00000001413AC620
void sub_00000001413AC620(Owner_00000001413AC620* pOwner, Words_00000001413AC620* pWords)
{
    Context_00000001413AC620* pContext = pOwner->pContext;
    void* pTarget = pContext->pTarget;
    Function_00000001413AC620 tCallback(g_0000000141803260, (unsigned long long)pContext);
    sub_00000001413AA030(pTarget, 10, pWords->p00, pWords->p08, &tCallback);
}
