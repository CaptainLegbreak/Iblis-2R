#include <new>

void sub_0000000140E59610(void* p1, char* p2);   // 0x0000000140E59610

struct Callback_1408DCBF0
{
    void* pContext;                                     // 0x00
    void (*pfnCallback)(void* p1, char* p2);           // 0x08
};

struct Array_1407A5400
{
    Callback_1408DCBF0* pData;              // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407A5400(Array_1407A5400* pVector, unsigned int nCapacity);   // 0x00000001407A5400

struct Object_1408DCBF0
{
    char unk0x00[0x30];
    Array_1407A5400 tCallbacks;            // 0x30
};


// Appends a callback entry (pContext with the handler at 0x140E59610) to the vector at 0x30, growing it by half
// plus 8 when full; does nothing when growing fails.
// 0x00000001408DCBF0
void sub_00000001408DCBF0(Object_1408DCBF0* pThis, void* pContext)
{
    Array_1407A5400* pVector = &pThis->tCallbacks;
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
        if (!sub_00000001407A5400(pVector, nNewCapacity))
            return;
    }
    pVector->nCount = nNewCount;
    void* pSlot = pVector->pData + nIndex;
    if (pSlot)
    {
        Callback_1408DCBF0* pEntry = (Callback_1408DCBF0*)pSlot;
        pEntry->pContext = pContext;
        pEntry->pfnCallback = sub_0000000140E59610;
    }
}
