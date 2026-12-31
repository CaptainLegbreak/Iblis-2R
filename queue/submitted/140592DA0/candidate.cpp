// iblis: std:c++17
struct GrowArray_1400D6190;
void sub_00000001400D60E0(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D60E0
int sub_00000001408AD220(void* pA, void* pB);   // 0x00000001408AD220
int sub_00000001408AD2B0(void* pA, void* pB);   // 0x00000001408AD2B0

// Which materials each kind of object has: one, five or two of them.
extern const int g_000000014164EBE0[1];   // 0x000000014164EBE0
extern const int g_000000014164EBE8[5];   // 0x000000014164EBE8
extern const int g_000000014164EC00[3];   // 0x000000014164EC00

struct Ids_140592DA0
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    void PushBack(const int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nSize == nCapacity)
            sub_00000001400D60E0(reinterpret_cast<GrowArray_1400D6190*>(this), nCapacity + 1);
        int* const pDst = pData + nSize;
        if (nIndex < nSize)
            *pDst = pData[nIndex];
        else
            *pDst = nValue;
        ++nSize;
    }
};
struct Model_140592DA0
{
    char a00[0xD0];
    int nKind;                              // 0xD0
};
struct Part_140592DA0
{
    char a00[0x10];
    int nMaterial;                          // 0x10
};
struct Parts_140592DA0
{
    Part_140592DA0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    char a10[0x58];
    int nMaterial;                          // 0x68
};
template <class T> struct Span
{
    const T* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
};
struct Shown_140592DA0
{
    char a00[0x38];
    Ids_140592DA0 tIds;                     // 0x38

    void Collect(Model_140592DA0* const& pModel, const Parts_140592DA0* pParts);
};
inline void* Name(int n) { return (void*)(unsigned long long)(unsigned int)n; }

// Collects the ids of the materials that a model shows: those of its kind, then those of the parts it wears.
// 0x0000000140592DA0
void Shown_140592DA0::Collect(Model_140592DA0* const& pModel, const Parts_140592DA0* pParts)
{
    const int* p = nullptr;
    unsigned int n = 0;
    const int nKind = pModel->nKind;
    if (nKind == 0)
    {
        p = g_000000014164EBE8;
        n = 5;
    }
    else if (nKind == 1)
    {
        p = g_000000014164EC00;
        n = 3;
    }
    else if (nKind == 2)
    {
        p = g_000000014164EBE0;
        n = 1;
    }
    for (unsigned int i = 0; i < n; ++i)
    {
        const int nId = sub_00000001408AD220(pModel, Name(p[i]));
        if (nId != -1)
            tIds.PushBack(nId);
    }
    if (pParts)
    {
        int nId = sub_00000001408AD2B0(pModel, Name(pParts->nMaterial));
        if (nId != -1)
            tIds.PushBack(nId);
        for (const Part_140592DA0 *p = pParts->pData, *pEnd = p + pParts->nSize; p != pEnd; ++p)
        {
             nId = sub_00000001408AD2B0(pModel, Name(p->nMaterial));
            if (nId != -1)
                tIds.PushBack(nId);
        }
    }
}
