struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Record_14011B700;
Record_14011B700* sub_000000014011B700(Record_14011B700* pThis, Record_14011B700* pOther);   // 0x000000014011B700

struct String_000000014005D040
{
    char* szData;                           // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10, negative: the text is in the buffer below
    char aBuffer[0x10];                     // 0x18

    ~String_000000014005D040()
    {
        if (nCapacity >= 0)
        {
            char* pOld = szData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct D2MovableHandleStrc
{
    void* pContext;                         // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    int nValue;                             // 0x18

    ~D2MovableHandleStrc() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
struct D2RecordNameStrc
{
    unsigned char nFlag;                    // 0x00
    String_000000014005D040 tName;          // 0x08
    int nValue;                             // 0x30
};
struct D2RecordHeadStrc
{
    D2RecordNameStrc tName;                 // 0x00
    D2MovableHandleStrc tHandle38;          // 0x38
    D2MovableHandleStrc tHandle58;          // 0x58
    D2MovableHandleStrc tHandle78;          // 0x78
    D2MovableHandleStrc tHandle98;          // 0x98
    unsigned char nFlagB8;                  // 0xB8
};
struct D2MovableRecordStrc
{
    D2RecordHeadStrc tHead;                 // 0x000
    D2MovableHandleStrc tHandleC0;          // 0x0C0
    D2MovableHandleStrc tHandleE0;          // 0x0E0
    unsigned char nFlag100;                 // 0x100
    int nValue104;                          // 0x104

    D2MovableRecordStrc(D2MovableRecordStrc&& tOther);   // 0x00000001400867D0
    __forceinline D2MovableRecordStrc& operator=(D2MovableRecordStrc&& tOther)
    {
        sub_000000014011B700(reinterpret_cast<Record_14011B700*>(this), reinterpret_cast<Record_14011B700*>(&tOther));
        return *this;
    }
};
template<class T> inline void Swap(T& a, T& b)
{
    T tOld(static_cast<T&&>(a));
    a = static_cast<T&&>(b);
    b = static_cast<T&&>(tOld);
}
struct Records_140C4E0B0
{
    D2MovableRecordStrc* pData;             // 0x00
    unsigned long long nSize;               // 0x08

    unsigned long long size() const { return nSize; }
    D2MovableRecordStrc& operator[](unsigned long long n) { return pData[n]; }
};
struct Model_140C4E0B0
{
    void* pUnk0x00;                         // 0x00
    Records_140C4E0B0* pRecords;            // 0x08

    Records_140C4E0B0* GetRecords() const { return pRecords; }
    bool SwapRecords(const unsigned char& nFirst, const unsigned char& nSecond)
    {
        bool bSwapped = false;
        Records_140C4E0B0* const p = GetRecords();
        if (p && nFirst < p->size() && nSecond < p->size())
        {
            Swap((*p)[nFirst], (*p)[nSecond]);

            bSwapped = true;
        }
        return bSwapped;
    }
};
struct ListWidget_140C4E0B0
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
    virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
    virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
    virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void RefreshItem(int nIndex);

    void sub_00000001406420D0(int nIndex, bool bNotify, int nMode);   // 0x00000001406420D0
    int GetSelected() const { return bSelected ? nSelected : -1; }

    char aUnk0x008[0x110];                  // 0x008
    int nSelected;                          // 0x118
    bool bSelected;                         // 0x11C
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
inline bool IsControllerUsed() { return g_0000000141DCF25F != 0; }

struct Panel_140C4E0B0
{
    char aUnk0x000[0x168];                  // 0x000
    Model_140C4E0B0 tModel;                 // 0x168
    char aUnk0x178[0x18];                   // 0x178
    ListWidget_140C4E0B0* pList;            // 0x190
};

// Moves the selected entry one place up or down in the list; the selection follows it when a controller is used.
// 0x0000000140C4E0B0
void sub_0000000140C4E0B0(Panel_140C4E0B0* pPanel, int nDirection)
{
    const int nFrom = pPanel->pList->GetSelected();
    const int nTo = nDirection == 0 ? nFrom - 1 : nFrom + 1;
    if (pPanel->tModel.SwapRecords(static_cast<unsigned char>(nFrom), static_cast<unsigned char>(nTo)))
    {
        pPanel->pList->RefreshItem(nFrom);
        pPanel->pList->RefreshItem(nTo);
        if (IsControllerUsed())
            pPanel->pList->sub_00000001406420D0(nTo, false, 2);
    }
}
