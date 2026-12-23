template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
struct Handle_140761B40
{
    union { unsigned long long nValue; struct { int nIndex; unsigned short nSerial; unsigned short nTable; }; };
};
inline Handle_140761B40 Make(int nIndex, unsigned short nSerial, unsigned short nTable) { Handle_140761B40 t; t.nIndex = nIndex; t.nTable = nTable; t.nSerial = nSerial; return t; }

struct Slot_140761B40
{
    int nIndex;                 // 0x000
    char pad004[0x154];
    int nRecord;                // 0x158
    char pad15C[0x3C];
    unsigned short nSerial;     // 0x198
    char pad19A[0x26];
};

struct Record_140761B40
{
    char pad00[0x90];
    unsigned short nSerial;     // 0x90
    char pad92[0xE];
};

struct Item
{
    char pad000[0x5F8];
    Slot_140761B40* pSlots;     // 0x5F8
    char pad600[0x4];
    int nSlots;                 // 0x604
    char pad608[0x20];
    Record_140761B40* pRecords; // 0x628
};

extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern const Handle_140761B40 g_0000000141659B68;   // 0x0000000141659B68

// Resolves a slot handle to the handle of the record it points at, or the invalid handle.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
// 0x0000000140761B40
Handle_140761B40 sub_0000000140761B40(Handle_140761B40 tHandle)
{
    if (0x800 > tHandle.nTable)
    {
        Item* pItem = g_00000001419966F8[tHandle.nTable];
        if (pItem && (unsigned int)tHandle.nValue != 0xFFFFFFFF)
        {
            int nIndex = (int)tHandle.nValue;
            if (nIndex >= 0 && nIndex < pItem->nSlots && pItem->pSlots[nIndex].nIndex == nIndex && tHandle.nSerial == pItem->pSlots[nIndex].nSerial)
            {
                int nRecord = pItem->pSlots[nIndex].nRecord;
                if (nRecord != -1)
                {
                    Handle_140761B40 tResult;
                    tResult.nIndex = nRecord;
                    tResult.nTable = tHandle.nTable;
                    tResult.nSerial = pItem->pRecords[nRecord].nSerial;
                    return tResult;
                }
            }
        }
    }
    return g_0000000141659B68;
}
