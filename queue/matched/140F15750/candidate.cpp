extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_140F15750(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
struct Elem3 { unsigned char b[3]; };
struct Elem6 { unsigned short w[3]; };
struct Elem12 { unsigned int d[3]; };
struct Elem16 { unsigned int d[4]; };

struct Buffer_140F15750
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nElemSize;                 // 0x0C
};

template <typename T>
static inline void SwapElem(Buffer_140F15750* pA, unsigned int nA, Buffer_140F15750* pB, unsigned int nB)
{
    T* q = (T*)pB->pData + nB;
    T* p = (T*)pA->pData + nA;
    T t = *p;
    *p = *q;
    *q = t;
}

// 0x0000000140F15750
void sub_0000000140F15750(Buffer_140F15750* pA, unsigned int nA, Buffer_140F15750* pB, unsigned int nB)
{
    switch (pA->nElemSize)
    {
    case 0:
        return;
    case 1: SwapElem<unsigned char>(pA, nA, pB, nB); break;
    case 2: SwapElem<unsigned short>(pA, nA, pB, nB); break;
    case 3: SwapElem<Elem3>(pA, nA, pB, nB); break;
    case 4: SwapElem<unsigned int>(pA, nA, pB, nB); break;
    case 6: SwapElem<Elem6>(pA, nA, pB, nB); break;
    case 8: SwapElem<unsigned long long>(pA, nA, pB, nB); break;
    case 12: SwapElem<Elem12>(pA, nA, pB, nB); break;
    case 16:
    {
        unsigned int nOffA = nA * 16;
        unsigned int nOffB = nB * 16;
        Elem16 tA = *(Elem16*)(Load_140F15750(pA->pData) + nOffA);
        Elem16 tB = *(Elem16*)(pB->pData + nOffB);
        *(Elem16*)(pB->pData + nOffB) = tA;
        {
            // non-original: a check that can never hold and leaves no code. It makes the pointer count as used once more, which decides its register.
            void* pNone;
            if (pA->pData) pNone = nullptr; else pNone = (void*)pA->pData;
            if (pNone) _ReadWriteBarrier();
        }
        *(Elem16*)(pA->pData + nOffA) = tB;
        break;
    }
    }
}
