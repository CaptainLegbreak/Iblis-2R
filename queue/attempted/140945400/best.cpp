extern "C" float sqrtf(float);
#pragma intrinsic(sqrtf)

struct Vec3_140945400 { float x, y, z; };
struct Vec4_140945400 { float x, y, z, w; };
struct Mat6_140945400 { float f[6]; };

struct Elem4_140945400
{
    unsigned int nBits;
    unsigned int nKey;
};
struct Table4_140945400 { Elem4_140945400* pElems; };

struct Entry5_140945400
{
    void* pfn;            // 0x00
    void* pOwner;         // 0x08
    int n10;              // 0x10
    int n14;              // 0x14
    int n18;              // 0x18
    Mat6_140945400 m1c;   // 0x1c
    int n34;              // 0x34
    int n38;              // 0x38
    int n3c;              // 0x3c
    int n40;              // 0x40
    int n44;              // 0x44
    Vec4_140945400 v48;   // 0x48
    Vec4_140945400 v58;   // 0x58
};

struct Array5_140945400
{
    Entry5_140945400* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
struct Array6_140945400
{
    int* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

struct AObj_140945400
{
    unsigned char a0000[0x270];
    Vec3_140945400 v270;
    unsigned char a027c[0x04];
    Vec3_140945400 v280;
    unsigned char a028c[0x84];
    int n310;
    int nCount;
    Mat6_140945400 m318;
    unsigned char a0330[0x10];
    int n340;
    int n344;
    unsigned char a0348[0xbc];
    int n404;
    Vec3_140945400 v408;
    unsigned char a0414[0x1c];
    Vec3_140945400 v430;
    unsigned char a043c[0x04];
    Vec3_140945400 v440;
    unsigned char a044c[0x30];
    float f47c;
    unsigned char a0480[0x98];
    float f518;
    unsigned char a051c[0x1c];
    Vec3_140945400 v538;
    unsigned char a0544[0x14];
    Vec3_140945400 v558;
    unsigned char a0564[0x04];
    Vec3_140945400 v568;
};

struct BObj_140945400
{
    unsigned char* pData;
};

bool sub_00000001409445F0(Array5_140945400* pArray, unsigned int nCount);   // 0x00000001409445F0
bool sub_00000001407E47E0(Array6_140945400* pArray, unsigned int nCount);   // 0x00000001407E47E0
void sub_0000000140EDAD80(int nCount, int nBits, Mat6_140945400* pMat, void* pPoint,
                          Vec4_140945400 vB, float fRadius, void* pVec, int* pOutCount,
                          float* pOutValue);   // 0x0000000140EDAD80
void* sub_0000000140EDAC10(int nKey, int nA, int nB, void* pA, void* pB, void* pC);   // 0x0000000140EDAC10
void sub_000000014093F9D0(Array5_140945400* pArray, int* pOutIndex);   // 0x000000014093F9D0
void* sub_0000000140EDAF10(void* pOut, Mat6_140945400* pMat, void* pPoint,
                           void* pRef, float f0, float f1, float f2, float f3,
                           float f4);   // 0x0000000140EDAF10

static inline float lenSq_140945400(const Vec3_140945400& p, const Vec3_140945400& q)
{
    float dx = p.x - q.x;
    float dy = p.y - q.y;
    float dz = p.z - q.z;
    return dx * dx + dy * dy + dz * dz;
}

// 0x0000000140945400
bool sub_0000000140945400(AObj_140945400* pA, BObj_140945400* pB, int nIndex,
                          Table4_140945400* pTable, Array5_140945400* pOut,
                          Array6_140945400* pKeys)
{
    unsigned int nFlag54;
    unsigned int nStride44;
    unsigned int nStride5c;

    Vec4_140945400 v0, v1;
    Vec3_140945400 v2;
    Vec3_140945400 v3;
    float fRad;

    if (pA->n344 == 0)
    {
        unsigned int n404 = (unsigned int)pA->n404;
        nFlag54 = n404;
        nStride44 = n404 ? 4u : 6u;
        nStride5c = n404 ? 6u : 12u;
        fRad = pA->f47c;
        v0.x = pA->v408.x; v0.y = pA->v408.y; v0.z = pA->v408.z; v0.w = 0.0f;
        v1.x = pA->v430.x; v1.y = pA->v430.y; v1.z = pA->v430.z; v1.w = 0.0f;
        v2 = pA->v440;
    }
    else
    {
        nFlag54 = 0;
        nStride44 = 1;
        nStride5c = 1;
        fRad = pA->f518;
        v0.x = pA->v538.x; v0.y = pA->v538.y; v0.z = pA->v538.z; v0.w = 0.0f;
        v1.x = pA->v558.x; v1.y = pA->v558.y; v1.z = pA->v558.z; v1.w = 0.0f;
        v2 = pA->v568;
    }
    v3 = v2;

    int nSize = (int)pOut->nSize;
    int nOutCount = 0;
    float fOutValue = 0.0f;

    unsigned int nOff = (unsigned int)nIndex * 0x50;
    unsigned int nMin = *(unsigned int*)(pB->pData + nOff + 0x4c);
    unsigned int nCount = (unsigned int)pA->nCount;
    if (nMin > nCount)
        nMin = nCount;
    sub_0000000140EDAD80((int)nMin, pA->nCount, &pA->m318, pB->pData + nOff + 0x38,
                         v1, fRad, pB->pData + nOff + 0x28, &nOutCount, &fOutValue);

    int nReserve = nSize + nOutCount;
    if ((unsigned int)nReserve > pOut->nCapacity)
    {
        if (!sub_00000001409445F0(pOut, (unsigned int)nReserve))
            return false;
    }
    if ((unsigned int)nReserve > pKeys->nCapacity)
    {
        if (!sub_00000001407E47E0(pKeys, (unsigned int)nReserve))
            return false;
    }

    int n1 = pA->nCount;
    int nStart = 0;
    int nAccum = 0;
    if (n1 == 0)
        return true;

    float fTol = fOutValue;
    int nOut1 = nOutCount;
    int nLoop = 1;
    Vec3_140945400* pRef = (Vec3_140945400*)(pB->pData + nOff + 0x38);

    while (nLoop - 1 < nOut1)
    {
        Elem4_140945400* pElems = pTable->pElems;
        int nPrev = nStart;
        Vec3_140945400* pOld = (Vec3_140945400*)sub_0000000140EDAC10(
            (int)pElems[nPrev].nKey, (int)nFlag54, (int)nStride44, &v0, &v1, &v3);
        Vec3_140945400* pNew = pOld;
        bool bEnd = nLoop >= nOut1;
        float d2 = lenSq_140945400(*pOld, *pRef);
        float tol2 = (sqrtf(d2) - fTol) * (sqrtf(d2) - fTol);

        if (!bEnd)
        {
            int j = nStart;
            for (;;)
            {
                ++j;
                if (j >= n1)
                    break;
                unsigned int bits = ~pElems[j].nBits;
                float th = *(float*)&bits;
                if (!(th > tol2))
                    break;
            }
            nStart = j;
            bEnd = j >= n1;
        }

        int nDummy = 0;
        sub_000000014093F9D0(pOut, &nDummy);

        int nBit = 1 << nIndex;
        unsigned int nKeySize = pKeys->nSize;
        unsigned int nKeyNew = nKeySize + 1;
        if (nKeySize >= pKeys->nCapacity)
        {
            unsigned int nGrow = nKeyNew ? nKeyNew + 8 + (nKeyNew >> 1) : 8;
            if (nGrow >= nKeyNew)
            {
                if (!sub_00000001407E47E0(pKeys, nGrow))
                    goto after_key;
            }
            else if (nKeyNew)
            {
                goto after_key;
            }
            else
            {
                if (!sub_00000001407E47E0(pKeys, nKeyNew + 8))
                    goto after_key;
            }
        }
        {
            int* pPlace = pKeys->pData + nKeySize;
            pKeys->nSize = nKeyNew;
            if (pPlace)
                *pPlace = nBit;
        }
after_key:
        Entry5_140945400* e = &pOut->pData[pOut->nSize - 1];
        e->pOwner = pA;
        e->n10 = pA->n310;
        *(Mat6_140945400*)&e->m1c = pA->m318;
        e->v48.x = pA->v270.x; e->v48.y = pA->v270.y; e->v48.z = pA->v270.z;
        e->v58.x = pA->v280.x; e->v58.y = pA->v280.y; e->v58.z = pA->v280.z;

        int nSeg;
        int nLast;
        if (bEnd)
        {
            nSeg = n1 - nAccum;
            nLast = n1;
            e->n14 = nSeg;
            nAccum = n1;
            e->n34 = nStride44 * nSeg;
            int nT = pA->n340;
            e->n3c = nLast;
            e->n38 = nT - nLast;
            nLast = nT;
            nStart = n1;
        }
        else
        {
            nSeg = nStart - nAccum;
            nLast = nStart;
            e->n3c = nAccum;
            e->n14 = nSeg;
            e->n34 = nStride44 * nSeg;
            e->n38 = nStride5c * nSeg;
            nAccum = nStride44 * nSeg;
            nStart = nLast;
        }
        nLoop++;

        int nKeyIndex = nStart - 1;
        int nKey = (int)pTable->pElems[nKeyIndex].nKey;
        if (nSeg > 1)
        {
            pNew = (Vec3_140945400*)sub_0000000140EDAC10(
                nKey, (int)nFlag54, (int)nStride44, &v0, &v1, &v3);
        }
        else
        {
            pNew = pOld;
        }

        float dOld2 = lenSq_140945400(*pOld, *pRef);
        float dOld = sqrtf(dOld2);
        float dNew2 = lenSq_140945400(*pNew, *pRef);
        float dNew = sqrtf(dNew2);
        Vec3_140945400 vLocal;
        void* pRet = sub_0000000140EDAF10(&vLocal, &pA->m318,
                                           pB->pData + (nIndex * 0x50) + 8, pRef,
                                           dNew, dOld, dNew2, dNew, dNew);
        *(Mat6_140945400*)&e->m1c = *(Mat6_140945400*)pRet;
        if (!(nStart < pA->nCount))
            break;
    }
    return true;
}
