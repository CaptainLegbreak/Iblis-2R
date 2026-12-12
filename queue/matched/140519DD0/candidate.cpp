// Bound member-function call: invokes the stored member function on the stored object with the three arguments.

class __multiple_inheritance Target;
typedef void (Target::*Method)(void* pA, void* pB, void* pC);

struct Binding
{
    void* pVtbl;
    Method pfnMethod;
    void* pReserved;
    Target* pTarget;
    void Invoke(void** ppA, void** ppB, void** ppC);
};

// 0x0000000140519DD0
void Binding::Invoke(void** ppA, void** ppB, void** ppC)
{
    Method pfn = pfnMethod;
    (pTarget->*pfn)(*ppA, *ppB, *ppC);
}
