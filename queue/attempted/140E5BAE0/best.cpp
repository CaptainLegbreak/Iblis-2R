// Sets the encoder's shapes for a frame: makes sure the state is ready (or resets it), registers its flush callback,
// then walks the draw list, tallying vertices, indices and flags and sorting the draws into the pending list.
#include <xmmintrin.h>
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Codec_140E64A90
{
    const void* pVtbl;                      // 0x00
    int nMode;                              // 0x08
    int nSizeA;                             // 0x0C
    int nSizeB;                             // 0x10
};
Codec_140E64A90* sub_0000000140E64A90(int nKind);   // 0x0000000140E64A90

struct Object_140E5BA60;
void sub_0000000140E5BA60(Object_140E5BA60* pThis);   // 0x0000000140E5BA60
struct State_140E5D280;
void sub_0000000140E5D280(State_140E5D280* pState, bool bContinue);   // 0x0000000140E5D280
void sub_0000000140E5D340();   // 0x0000000140E5D340
struct Array_140775090;
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
struct Array_1407A5400;
bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400
void sub_0000000140776D20(void* pDest, const void* pSource, long long nLength);   // 0x0000000140776D20
bool sub_0000000140776F10(float fValue);   // 0x0000000140776F10
extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Draw_140E5BAE0
{
    int n00;                                // 0x00
    unsigned int nCount;                    // 0x04
    char pad08[0x28];
    float fLimit;                           // 0x30
    unsigned char nFlags34;                 // 0x34
    unsigned char n35;                      // 0x35
    unsigned char n36;                      // 0x36
    char pad37[0x21];
    unsigned int nKind;                     // 0x58
};

struct Callback_140E5BAE0
{
    void* pTarget;                          // 0x00
    void (*pfn)();                          // 0x08

    Callback_140E5BAE0(void* p, void (*pf)()) : pTarget(p), pfn(pf) {}
};

inline bool ReserveArray(Callback_140E5BAE0**  pArray, unsigned int n) { return sub_00000001407A5400((Array_1407A5400*)pArray, n); }
inline bool ReserveArray(Draw_140E5BAE0*** pArray, unsigned int n) { return sub_0000000140775090((Array_140775090*)pArray, n); }

template <class T>
struct Array_140E5BAE0
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool Reserve(unsigned int n) { return ReserveArray(&pData, n); }
    bool Grow(unsigned int nNew)
    {
        unsigned int nWanted;
        if (!nNew)
        {
            nWanted = 8;
        }
        else
        {
            nWanted = nNew + 8 + (nNew >> 1);
            if (nWanted < nNew)
                return false;
        }
        return Reserve(nWanted);
    }
    void PushBack(const T& tValue)
    {
        const unsigned int nOld = nSize;
        const unsigned int nNew = nOld + 1;
        if (nOld >= nCapacity && !Grow(nNew))
            return;
        nSize = nNew;
        new (&pData[nOld]) T(tValue);
    }
    template <class A, class B>
    void PushBack(A tA, B tB)
    {
        const unsigned int nOld = nSize;
        if (nOld >= nCapacity && !Grow(nOld + 1))
            return;
        nSize = nOld + 1;
        new (&pData[nOld]) T(tA, tB);
    }
    void Insert(unsigned int nAt, const T& tValue)
    {
        const unsigned int nOld = nSize;
        if (nOld >= nCapacity && !Grow(nOld + 1))
            return;
        if (nAt < nOld)
            sub_0000000140776D20(&pData[nAt] + 1, &pData[nAt], (unsigned long long)(nOld - nAt) * sizeof(T));
        new (&pData[nAt]) T(tValue);
        ++nSize;
    }
};

struct State_140E5BAE0
{
    char pad00[0x70];
    Array_140E5BAE0<Callback_140E5BAE0> tCallbacks;   // 0x70
    char pad80[9];
    bool b89;                               // 0x89
    bool b8A;                               // 0x8A
    unsigned char n8B;                      // 0x8B
    bool b8C;                               // 0x8C
    char pad8D[3];
    Array_140E5BAE0<Draw_140E5BAE0*> tDraws;   // 0x90
    char padA0[8];
    long volatile nReady;                   // 0xA8
    char padAC[4];
    Codec_140E64A90* pCodec;                // 0xB0
    unsigned int nQuadDraws;                // 0xB8
    unsigned int nQuads;                    // 0xBC
    char padC0[0x68];
    unsigned int nTotal;                    // 0x128
    unsigned int nTotalA;                   // 0x12C
    unsigned int nTotalB;                   // 0x130
    float fLimit;                           // 0x134
    char aCodecs[0x38];                     // 0x138

    Codec_140E64A90** GetCodecs()
    {
        return (Codec_140E64A90**)(((unsigned long long)aCodecs + 7) & ~7ULL);
    }
    Codec_140E64A90* GetCodec(unsigned int nKind)
    {
        Codec_140E64A90* pCodec = GetCodecs()[nKind];
        if (!pCodec)
        {
            pCodec = sub_0000000140E64A90(nKind);
            GetCodecs()[nKind] = pCodec;
        }
        return pCodec;
    }
};

// 0x0000000140E5BAE0
bool sub_0000000140E5BAE0(State_140E5BAE0* pState, Array_140E5BAE0<Draw_140E5BAE0*>* pList)
{
    if (!pState->nReady)
        sub_0000000140E5D280((State_140E5D280*)pState, true);
    else
        sub_0000000140E5BA60((Object_140E5BA60*)pState);

    Array_140E5BAE0<Draw_140E5BAE0*>& tDraws = pState->tDraws;
    if (pList->nSize > tDraws.nCapacity && !tDraws.Reserve(pList->nSize))
        return false;

    pState->tCallbacks.PushBack(pState, sub_0000000140E5D340);

    float fLimit = g_0000000141F78F58;
    for (unsigned int i = 0; i < pList->nSize; ++i)
    {
        Draw_140E5BAE0* pDraw = pList->pData[i];
        const unsigned int nOld = pState->tDraws.nSize;
        unsigned int nCount = pDraw->nCount;
        Codec_140E64A90* pCodec = pState->GetCodec(pDraw->nKind);
        if (!pCodec)
            return false;
        unsigned int nSizeA = pCodec->nSizeA;
        if (!nSizeA)
            return false;
        unsigned int nSizeB = pCodec->nSizeB;
        if (!nSizeB)
            return false;

        pState->nTotal += nCount;
        pState->nTotalA += nSizeA * nCount;
        pState->nTotalB += nSizeB * nCount;
        if (pDraw->fLimit > 0.0f)
            fLimit = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fLimit), _mm_set_ss(pDraw->fLimit)));

        pState->b89 = pState->b89 || (nOld != 0 && pState->GetCodec(tDraws.pData[0]->nKind)->nSizeB != nSizeB);
        pState->b8A = pState->b8A || (pDraw->nFlags34 & 1);
        pState->n8B = pDraw->n36;
        pState->b8C = pState->b8C || (pDraw->nFlags34 & 0x40);

        if (nSizeA == 4)
        {
            pState->tDraws.Insert(pState->nQuadDraws, pDraw);
            ++pState->nQuadDraws;
            pState->nQuads += nCount;
        }
        else if (nSizeA == 6)
        {
            tDraws.PushBack(pDraw);
        }
    }

    if (sub_0000000140776F10(fLimit))
        pState->fLimit = fLimit;
    if (pState->tDraws.nSize > 0 && !pState->b89)
        pState->pCodec = pState->GetCodec(tDraws.pData[0]->nKind);
    return pState->nTotal > 0;
}
