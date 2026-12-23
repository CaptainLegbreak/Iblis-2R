#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

struct Text_1407E5650;
bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB);   // 0x00000001407E5650

struct Item_1407E72D0
{
    void* p0x00;
    char aKey[8];                           // 0x08
};

// A growable array: grown by half plus 8 when full.
struct Array_1407E72D0
{
    typedef Item_1407E72D0* Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline int Add(Item_1407E72D0* pItem)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            *(Element*)pSlot = pItem;
        return nIndex;
    }
};

struct List_1407E72D0
{
    virtual void Slot0();
    virtual void OnAdd(Item_1407E72D0* pItem);

    char pad0x08[0x08];
    char aKey[8];                           // 0x10
    Array_1407E72D0 tItems;                 // 0x18
};

// Adds an item that suits the list and tells the list about it. False when it does not suit or memory runs out.
// 0x00000001407E72D0
bool sub_00000001407E72D0(List_1407E72D0* pThis, Item_1407E72D0* pItem)
{
    if (!sub_00000001407E5650(*(const Text_1407E5650*)pItem->aKey, *(const Text_1407E5650*)pThis->aKey))
        return false;
    if (pThis->tItems.Add(pItem) == g_0000000141D38140)
        return false;
    pThis->OnAdd(pItem);
    return true;
}
