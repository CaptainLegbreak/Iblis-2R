struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct Row_1406B0530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetEnabled(bool b);                   // vtable + 0x48
    virtual void SetVisible(bool b);                   // vtable + 0x50
    char unk0x08[0x70 - 0x08];
    D2UIRectStrc tRect;                                // +0x70
    char unk0x80[0x55C - 0x80];
    int nId;                                           // +0x55C
};
// A function object kept in 0x28 bytes, or on the heap when the first bit is set.
template <class T>
struct Callback_1406B0530
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;                     // +0x00
        char aStorage[0x28];
    };
    __forceinline T* Get() { return bHeap ? (T*)(nValue & ~1ull) : (T*)this; }
};
struct IGetRect_1406B0530
{
    virtual void Destroy(int nFlags);
    virtual D2UIRectStrc Call(const int& nIndex);      // vtable + 0x08
};
struct ISetRow_1406B0530
{
    virtual void Destroy(int nFlags);
    virtual void Call(Row_1406B0530* pRow, const int& nIndex);   // vtable + 0x08
};
struct List_1406B0530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void OnSizeChanged(int nIndex);            // vtable + 0xE0
    char unk0x08[0x178 - 0x08];
    Callback_1406B0530<ISetRow_1406B0530> tSetRow;     // +0x178
    Callback_1406B0530<IGetRect_1406B0530> tGetRect;   // +0x1A0
    char unk0x1C8[0x1CC - 0x1C8];
    int nUsedRows;                                     // +0x1CC
    Row_1406B0530** ppRows;                            // +0x1D0
    unsigned long long nRows;                          // +0x1D8
    char unk0x1E0[0x1E8 - 0x1E0];
    D2UIRectStrc* pRects;                              // +0x1E8
    int nRects;                                        // +0x1F0

    __forceinline D2UIRectStrc AskRect(int nIndex, const D2UIRectStrc& tOld)
    {
        if (IGetRect_1406B0530* pCall = tGetRect.Get())
            return tGetRect.Get()->Call(nIndex);
        return tOld;
    }
    __forceinline Row_1406B0530* FindRow(int nIndex)
    {
        if (nUsedRows)
        {
            const int nFirst = ppRows[0]->nId;
            if (nIndex >= nFirst)
            {
                const int nLast = (unsigned long long)nUsedRows < nRows ? nUsedRows : (int)nRows;
                if (nIndex <= ppRows[nLast - 1]->nId)
                {
                    const int i = nIndex - nFirst;
                    if (i >= 0 && (unsigned long long)i < nRows)
                        return ppRows[i];
                }
            }
        }
        return nullptr;
    }
    void Refresh(int nIndex);
};

// Asks for the place of an entry again, hands the entry to the row that shows it, and tells the list when the size changed.
// 0x00000001406B0530
void List_1406B0530::Refresh(int nIndex)
{
    if (nIndex < 0 || nIndex >= nRects)
        return;
    const D2UIRectStrc tOld = pRects[nIndex];
    const D2UIRectStrc tAsked = AskRect(nIndex, tOld);
    const D2UIRectStrc tNew = tAsked;
    if (Row_1406B0530* pRow = FindRow(nIndex))
    {
        pRow->SetEnabled(true);
        pRow->SetVisible(true);
        tSetRow.Get()->Call(pRow, nIndex);
        pRow->tRect = tNew;
    }
    pRects[nIndex] = tAsked;
    if (tOld.tSize.nX != tNew.tSize.nX || tOld.tSize.nY != tNew.tSize.nY)
        OnSizeChanged(nIndex);
}
