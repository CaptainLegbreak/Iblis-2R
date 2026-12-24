extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void* Entry_1408505F0;
// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408505F0
{
    Entry_1408505F0* pFirst;                // 0x00
    Entry_1408505F0* pAssign;               // 0x08
    Entry_1408505F0* pLast;                 // 0x10
};
inline Entry_1408505F0* CopyRange(const Entry_1408505F0* pFirst, const Entry_1408505F0* pLast, Entry_1408505F0* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(Entry_1408505F0));
    return pDest + (pLast - pFirst);
}
struct Vector_1408505F0
{
    Entry_1408505F0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // noalias (non-original): link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_1408505F0 InsertGap(Entry_1408505F0* pPosition, unsigned long long n);   // 0x00000001408505F0

    void Assign(const Entry_1408505F0* pFirst, const Entry_1408505F0* pLast)
    {
        nSize = 0;
        Gap_1408505F0 tGap = InsertGap(pData, pLast - pFirst);
        const unsigned long long nOld = tGap.pAssign - tGap.pFirst;
        if (nOld)
        {
            CopyRange(pFirst, pFirst + nOld, tGap.pFirst);
            pFirst += nOld;
        }
        CopyRange(pFirst, pLast, tGap.pAssign);
    }
};
struct Map_88AEA0;
struct Value_88AEA0;
Value_88AEA0* sub_0000000140819AA0(Map_88AEA0* self, const int* key);   // 0x0000000140819AA0

struct Object_1407E4270
{
    char unk0x00[0x90];
    char aLists[0x20];                      // 0x90
};

// Empties the list kept under key 12.
// non-original: the unused parameters stand for registers the callers may set; they keep the home slots as in the original
// 0x00000001407E4270
Object_1407E4270* sub_00000001407E4270(Object_1407E4270* pThis, long long nUnused1, long long nUnused2, long long nUnused3)
{
    Object_1407E4270*& rThis = pThis;
    const int nKey = 12;
    Vector_1408505F0* pList = reinterpret_cast<Vector_1408505F0*>(sub_0000000140819AA0(reinterpret_cast<Map_88AEA0*>(rThis->aLists), &nKey));
    pList->Assign(nullptr, nullptr);
    return rThis;
}
