// Bound member-function call: invokes the stored member function on the stored object with the two arguments.

class __multiple_inheritance Target;
typedef void (Target::*Method)(void* pA, void* pB);

struct Binding_1404ABAA0
{
    void* pVtbl;
    Method pfnMethod;
    void* pReserved;
    Target* pTarget;
    void Invoke(void** ppA, void** ppB);
};

// 0x00000001404ABAA0
void Binding_1404ABAA0::Invoke(void** ppA, void** ppB)
{
    Method pfn = pfnMethod;
    (pTarget->*pfn)(*ppA, *ppB);
}
