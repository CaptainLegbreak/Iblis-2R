// Clears a vector of small-buffer callables: destroys each one, then sets the size to zero.
struct Callable_141118CD0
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
struct Function_141118CD0
{
    unsigned long long nWord;
    unsigned long long aCapture[4];
    ~Function_141118CD0()
    {
        Callable_141118CD0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141118CD0*)(nWord & ~1ull) : (Callable_141118CD0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Vector_141118CD0
{
    Function_141118CD0* pData;              // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x0000000141118CD0
void sub_0000000141118CD0(Vector_141118CD0* pVector)
{
    Function_141118CD0* pEnd = pVector->pData + pVector->nSize;
    for (Function_141118CD0* p = pVector->pData; p != pEnd; ++p)
        p->~Function_141118CD0();
    pVector->nSize = 0;
}
