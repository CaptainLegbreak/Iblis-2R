// 0x00000001407E58E0  a new string from characters [nStart, nEnd) of a text (empty when the range is empty)
#include <intrin.h>
struct Body{virtual void Destroy(int);volatile long refs;unsigned unknown;int flags;char gap[0xC];union{char local[1];char* external;};const char* Data()const{return flags<0?external:local;}};
struct Ref{Body* p;Ref(){}Ref(const Ref& o):p(o.p){if(p)_InterlockedIncrement(&p->refs);}~Ref();};
typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
void sub_000000014061D0E0(Ref*,Body*); // 0x000000014061D0E0
// iblis: differs inferred local-prefix layout names; physical pointer fields and refcount semantics agree with canonical SharedRef.
Ref* sub_00000001407E4980(Ref*,const char*,int); // 0x00000001407E4980
// iblis: differs explicit observed Win64 output-pointer return model: native consumes RAX as initialized output Ref pointer; canonical void declaration omits this observed result.
inline Ref::~Ref(){Body* body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(body,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(body,0);}}

struct RefCopy_1407E58E0
{
    Body* p;
    RefCopy_1407E58E0(const Ref& o) : p(o.p) { if (p) _InterlockedIncrement(&p->refs); }
    ~RefCopy_1407E58E0()
    {
        if (p && _InterlockedExchangeAdd(&p->refs, -1) == 1)
        {
            struct { Body* v; } bodyHeld;   // non-original: a one-member struct decides the register
    bodyHeld.v = p;
            bodyHeld.v->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(bodyHeld.v, 0);
            else
                reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(bodyHeld.v, 0);
        }
    }
};

inline void Swap_1407E58E0(Body*& a, Body*& b) { Body* t = a; a = b; b = t; }

// 0x00000001407E58E0
Ref* sub_00000001407E58E0(Ref* pOut, const char* pText, int nStart, int nEnd)
{
    pOut->p = 0;
    if (nStart != nEnd)
    {
        Ref tTemporary;
        RefCopy_1407E58E0 tCopy(*sub_00000001407E4980(&tTemporary, pText + (unsigned)nStart, nEnd - nStart));
        Swap_1407E58E0(pOut->p, tCopy.p);
        sub_000000014061D0E0(reinterpret_cast<Ref*>(&tCopy), nullptr);
    }
    return pOut;
}
