#include <new>

extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

struct Text_140774530;
bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB);   // 0x0000000140774530

struct Item_1407761B0
{
    void* p0x00;
    char aKey[8];                           // 0x08
};

// A growable array: grown by half plus 8 when full.
struct Array_1407761B0
{
    typedef Item_1407761B0* Element;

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

    __forceinline int Add(Item_1407761B0* pItem)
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
                    return g_0000000141C48F60;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            *(Element*)pSlot = pItem;
        return nIndex;
    }
};

struct List_1407761B0
{
    virtual void Slot0();
    virtual void OnAdd(Item_1407761B0* pItem);

    char pad0x08[0x08];
    char aKey[8];                           // 0x10
    Array_1407761B0 tItems;                 // 0x18
};

// Adds an item that suits the list and tells the list about it. False when it does not suit or memory runs out.
// 0x00000001407761B0
bool sub_00000001407761B0(List_1407761B0* pThis, Item_1407761B0* pItem)
{
    if (!sub_0000000140774530(*(const Text_140774530*)pItem->aKey, *(const Text_140774530*)pThis->aKey))
        return false;
    if (pThis->tItems.Add(pItem) == g_0000000141C48F60)
        return false;
    pThis->OnAdd(pItem);
    return true;
}
