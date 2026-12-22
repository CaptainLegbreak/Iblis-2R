// Registers a listener with a list: an active one is appended as it is, an inactive one through a bound call.
extern int g_0000000141D38140;   // 0x0000000141D38140
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
#include <new>

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, 0);
            else
                sub_00000001407E3030(pMemory, 0);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

struct Delegate_14094E5A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Array_14094E5A0
{
    Delegate_14094E5A0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
Array_14094E5A0* sub_000000014094E5A0(Array_14094E5A0* pArray, const Delegate_14094E5A0* pDelegate);   // 0x000000014094E5A0

struct Listener_140EEB6E0;
void sub_0000000140EEBB40(void* pListener);   // 0x0000000140EEBB40

// A growable array of listeners: grown by half plus 8 when full.
struct ListenerArray_140EEB6E0
{
    typedef Listener_140EEB6E0* Element;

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

    __forceinline void Add(Element const& tValue)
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
                    return;
            }
            if (!SetCapacity(nGrow))
                return;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            *(Element*)pSlot = tValue;
    }
};

struct ListenerList_140EEB6E0
{
    Array_14094E5A0 tCalls;                 // 0x00
    unsigned char a10[0x48];
    ListenerArray_140EEB6E0 tListeners;     // 0x58
    unsigned char a68[0xD4 - 0x68];
    bool bActive;                           // 0xD4
};

struct Listener_140EEB6E0
{
    int nActive;                            // 0x00 (negative: as the list says)
    unsigned char a04[0x15C];
    void* pContext;                         // 0x160
    int nContext;                           // 0x168

    bool Register(ListenerList_140EEB6E0* pList, void* pContextIn, int nContextIn);
};

// 0x0000000140EEB6E0
bool Listener_140EEB6E0::Register(ListenerList_140EEB6E0* pList, void* pContextIn, int nContextIn)
{
    bool bAppend;
    if (nActive >= 0)
        bAppend = nActive != 0;
    else
        bAppend = pList->bActive;
    if (bAppend)
    {
        pContext = pContextIn;
        nContext = nContextIn;
        pList->tListeners.Add(this);
    }
    else
    {
        pContext = nullptr;
        nContext = 0;
        Delegate_14094E5A0 tCall = { this, sub_0000000140EEBB40 };
        sub_000000014094E5A0(&pList->tCalls, &tCall);
    }
    return true;
}
