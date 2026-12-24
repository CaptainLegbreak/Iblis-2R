extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memmove)

struct Rect_140640FF0
{
    int nX, nY, nWidth, nHeight;
};
struct RectArray_140640FF0
{
    Rect_140640FF0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Erase(Rect_140640FF0* pWhere)
    {
        Rect_140640FF0* const pNext = pWhere + 1;
        Rect_140640FF0* const pEnd = pData + nSize;
        memmove(pWhere, pNext, (pEnd - pNext) * sizeof(Rect_140640FF0));
        --nSize;
    }
};

struct RowWidget_140640FF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);

    char unk0x008[0x55C - 0x008];
    int nRow;                               // 0x55C
    char unk0x560[0x5A0 - 0x560];
    void* pList;                            // 0x5A0
};
struct RowArray_140640FF0
{
    RowWidget_140640FF0** ppData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Callable_140640FF0
{
    virtual void Destroy(bool bFree);
    virtual void Call(RowWidget_140640FF0* pRow, const int& nIndex);
};
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_140640FF0
{
    union { unsigned char bHeap : 1; unsigned long long nValue; };
    unsigned long long aStorage[4];

    Callable_140640FF0* Get() const { return bHeap ? (Callable_140640FF0*)(nValue & ~1ull) : (Callable_140640FF0*)this; }
    explicit operator bool() const { return Get() != nullptr; }
    void operator()(RowWidget_140640FF0* pRow, int nIndex) const { Get()->Call(pRow, nIndex); }
};

inline int Clamp_140640FF0(int n, int nLow, int nHigh) { return n < nLow ? nLow : nHigh < n ? nHigh : n; }

struct ListWidget_140640FF0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual void ScrollTo(int nIndex);      // slot 28 (+0xE0)

    char unk0x008[0x178 - 0x008];
    Function_140640FF0 fnFill;              // 0x178
    char unk0x1A0[0x1CC - 0x1A0];
    int nRows;                              // 0x1CC
    RowArray_140640FF0 tRows;               // 0x1D0
    RectArray_140640FF0 tRects;             // 0x1E8

    void RemoveItem(int nIndex);
};

// Takes an item out of the list: a row too many goes away, and the rows from there on are filled again.
// 0x0000000140640FF0
void ListWidget_140640FF0::RemoveItem(int nIndex)
{
    const int nOld = (int)tRects.nSize;
    if (nIndex < 0 || nIndex >= nOld)
        nIndex = nOld;
    const int nHeldRows = (int)tRows.nSize;
    if (nRows <= nHeldRows && nOld <= nHeldRows)
    {
        RowWidget_140640FF0* const pRow = tRows.ppData[nRows - 1];
        pRow->SetVisible(false);
        pRow->SetEnabled(false);
        --nRows;
    }
    tRects.Erase(tRects.pData + nIndex);
    const int nCount = (int)tRects.nSize;
    if (nRows != 0)
    {
        RowWidget_140640FF0** const ppRows = tRows.ppData;
        const unsigned long long nHeld = tRows.nSize;
        const int nFirst = ppRows[0]->nRow;
        if (nIndex >= nFirst)
        {
            if (nIndex <= ppRows[((unsigned long long)nRows < nHeld ? nRows : (int)nHeld) - 1]->nRow)
            {
                int nItem = nIndex;
                for (int i = nIndex - nFirst; i < nRows; ++i)
                {
                    if (nItem >= nCount)
                        break;
                    if (fnFill)
                    {
                        RowWidget_140640FF0* const pRow = tRows.ppData[i];
                        fnFill(pRow, nItem);
                        pRow->nRow = nItem;
                        ++nItem;
                        pRow->pList = this;
                    }
                }
            }
        }
    }
    if (nCount > 0)
        ScrollTo(Clamp_140640FF0(nIndex, 0, nCount - 1));
}
