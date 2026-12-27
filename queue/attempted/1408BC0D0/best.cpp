#include <intrin.h>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern int g_0000000141C48F60;   // 0x0000000141C48F60
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20
struct Row_1408BC0D0
{
    char pad000[0x1F8];
};
struct Table_1408BC0D0
{
    char pad000[0x298];
    unsigned int* pSparse;                  // 0x298
    unsigned int nSparseBytes;              // 0x2A0
    char pad2A4[4];
    unsigned int nCount;                    // 0x2A8
    unsigned int nFirstFree;                // 0x2AC
    Row_1408BC0D0* pRows;                          // 0x2B0
    unsigned int nRows;                     // 0x2B8

    unsigned int* At(unsigned int n) { return &pSparse[n]; }
};
struct Signal_1408BC0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Stop();
};
struct Object_1408BC0D0
{
    virtual void Destroy(unsigned int nFlags);

    char pad08[0x28];
    char tSection[0x68];                    // 0x30
    Signal_1408BC0D0 tSignal;                      // 0x98
};
void sub_00000001408C2490(Object_1408BC0D0* pObject, Table_1408BC0D0* pTable);   // 0x00000001408C2490
void sub_00000001408C26A0(void* pThis);   // 0x00000001408C26A0
struct Holder_1408C13F0;
void sub_00000001408C13F0(void* pContext, Holder_1408C13F0* pHolder);   // 0x00000001408C13F0
struct Handle_1408BC0D0
{
    Object_1408BC0D0* pObject;                     // 0x00
    void* p08;                              // 0x08
    unsigned int nIndex;                    // 0x10
};
struct Owner_1408BC0D0
{
    void* p00;                              // 0x00
    Table_1408BC0D0* pTable;                       // 0x08
    void* p10;                              // 0x10
    Holder_1408C13F0** ppHolders;           // 0x18
};
inline void Move(Row_1408BC0D0* a, const Row_1408BC0D0* b, unsigned long long n) { sub_0000000140776D20(a, b, n * sizeof(Row_1408BC0D0)); }
inline void Free(Table_1408BC0D0* pTable, unsigned int* pSlot, unsigned int nIndex)
{
    *pSlot = g_0000000141C48F60;
    --pTable->nCount;
    if (nIndex < pTable->nFirstFree)
        pTable->nFirstFree = nIndex;
}
inline void Shift(Table_1408BC0D0* pTable, unsigned int nRow)
{
    const unsigned int nNext = nRow + 1;
    const unsigned int nLeft = pTable->nRows - nNext;
    if (nLeft)
        sub_0000000140776D20(&pTable->pRows[nRow], &pTable->pRows[nNext], nLeft * 0x1F8ull);
    pTable->nRows = nLeft + nRow;
}
inline void Lower(Table_1408BC0D0* pTable, unsigned int nRow)
{
    for (unsigned int i = 0; i < pTable->nSparseBytes / 4; ++i)
    {
        unsigned int& r = pTable->pSparse[i];
        if (r != g_0000000141C48F60 && r > nRow)
            --r;
    }
}
inline void Erase_1408BC0D0(Table_1408BC0D0* pTable, unsigned int nIndex)
{
    unsigned int* pSlot = &pTable->pSparse[nIndex];
    const unsigned int nRow = *pSlot;
    Free(pTable, pSlot, nIndex);
    Shift(pTable, nRow);
    Lower(pTable, nRow);
}

// Takes a row out of the table, closes what the handle holds and drops the row's holder.
// 0x00000001408BC0D0
void sub_00000001408BC0D0(Owner_1408BC0D0* pThis, Handle_1408BC0D0* pHandle)
{
    Erase_1408BC0D0(pThis->pTable, pHandle->nIndex);
    if (Object_1408BC0D0* pObject = pHandle->pObject)
    {
        EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pObject->tSection));
        pObject->tSignal.Stop();
        LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pObject->tSection));
        sub_00000001408C2490(pHandle->pObject, pThis->pTable);
        sub_00000001408C26A0(pHandle->pObject);
        Object_1408BC0D0* pOld = pHandle->pObject;
        pHandle->pObject = nullptr;
        if (pOld)
            pOld->Destroy(1);
    }
    Holder_1408C13F0*& pHolder = pThis->ppHolders[pHandle->nIndex];
    Holder_1408C13F0* pOldHolder = pHolder;
    pHolder = nullptr;
    if (pOldHolder)
        sub_00000001408C13F0(nullptr, pOldHolder);
}
