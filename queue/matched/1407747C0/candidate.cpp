// 0x00000001407747C0  a new string from characters [nStart, nEnd) of a text (empty when the range is empty)
#include <intrin.h>
struct Body{virtual void Destroy(int);volatile long refs;unsigned unknown;int flags;char gap[0xC];union{char local[1];char* external;};const char* Data()const{return flags<0?external:local;}};
struct Ref{Body* p;Ref(){}Ref(const Ref& o):p(o.p){if(p)_InterlockedIncrement(&p->refs);}~Ref();};
typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
void sub_00000001405AD780(Ref*,Body*); // 0x00000001405AD780
// iblis: differs inferred local-prefix layout names; physical pointer fields and refcount semantics agree with canonical SharedRef.
Ref* sub_0000000140773860(Ref*,const char*,int); // 0x0000000140773860
// iblis: differs explicit observed Win64 output-pointer return model: native consumes RAX as initialized output Ref pointer; canonical void declaration omits this observed result.
inline Ref::~Ref(){Body* body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141CF8068)g_0000000141CF8068(body,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(body,0);}}

struct RefCopy_1407747C0
{
    Body* p;
    RefCopy_1407747C0(const Ref& o) : p(o.p) { if (p) _InterlockedIncrement(&p->refs); }
    ~RefCopy_1407747C0()
    {
        if (p && _InterlockedExchangeAdd(&p->refs, -1) == 1)
        {
            struct { Body* v; } bodyHeld;   // non-original: a one-member struct decides the register
    bodyHeld.v = p;
            bodyHeld.v->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(bodyHeld.v, 0);
            else
                reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(bodyHeld.v, 0);
        }
    }
};

inline void Swap_1407747C0(Body*& a, Body*& b) { Body* t = a; a = b; b = t; }

// 0x00000001407747C0
Ref* sub_00000001407747C0(Ref* pOut, const char* pText, int nStart, int nEnd)
{
    pOut->p = 0;
    if (nStart != nEnd)
    {
        Ref tTemporary;
        RefCopy_1407747C0 tCopy(*sub_0000000140773860(&tTemporary, pText + (unsigned)nStart, nEnd - nStart));
        Swap_1407747C0(pOut->p, tCopy.p);
        sub_00000001405AD780(reinterpret_cast<Ref*>(&tCopy), nullptr);
    }
    return pOut;
}
