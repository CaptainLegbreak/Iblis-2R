void sub_0000000140EDD8E0(void* p1, char* p2);   // 0x0000000140EDD8E0

struct Callback_14094E520
{
    void* pContext;                                     // 0x00
    void (*pfnCallback)(void* p1, char* p2);           // 0x08
};

struct Vector_14094E520
{
    Callback_14094E520* pData;              // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Vector_14094E520* pVector, unsigned int nCapacity);   // 0x0000000140816520

struct Object_14094E520
{
    char unk0x00[0x30];
    Vector_14094E520 tCallbacks;            // 0x30
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Appends a callback entry (pContext with the handler at 0x140EDD8E0) to the vector at 0x30, growing it by half
// plus 8 when full; does nothing when growing fails.
// 0x000000014094E520
void sub_000000014094E520(Object_14094E520* pThis, void* pContext)
{
    Vector_14094E520* pVector = &pThis->tCallbacks;
    unsigned int nIndex = pVector->nCount;
    unsigned int nNewCount = nIndex + 1;
    if (nIndex >= pVector->nCapacity)
    {
        unsigned int nNewCapacity;
        if (!nNewCount)
            nNewCapacity = nNewCount + 8;
        else
        {
            nNewCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nNewCapacity < nNewCount)
                return;
        }
        if (!sub_0000000140816520(pVector, nNewCapacity))
            return;
    }
    pVector->nCount = nNewCount;
    void* pSlot = pVector->pData + nIndex;
    if (pSlot)
    {
        Callback_14094E520* pEntry = (Callback_14094E520*)pSlot;
        pEntry->pContext = pContext;
        pEntry->pfnCallback = sub_0000000140EDD8E0;
    }
}
