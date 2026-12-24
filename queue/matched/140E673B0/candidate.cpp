// Registers a listener with a list: an active one is appended as it is, an inactive one through a bound call.
extern int g_0000000141C48F60;   // 0x0000000141C48F60
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
#include <new>

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, 0);
            else
                sub_0000000140771F10(pMemory, 0);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

struct Delegate_1408DCC70
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Array_1408DCC70
{
    Delegate_1408DCC70* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
Array_1408DCC70* sub_00000001408DCC70(Array_1408DCC70* pArray, const Delegate_1408DCC70* pDelegate);   // 0x00000001408DCC70

struct Listener_140E673B0;
void sub_0000000140E67810(void* pListener);   // 0x0000000140E67810

// A growable array of listeners: grown by half plus 8 when full.
struct ListenerArray_140E673B0
{
    typedef Listener_140E673B0* Element;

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

struct ListenerList_140E673B0
{
    Array_1408DCC70 tCalls;                 // 0x00
    unsigned char a10[0x48];
    ListenerArray_140E673B0 tListeners;     // 0x58
    unsigned char a68[0xD4 - 0x68];
    bool bActive;                           // 0xD4
};

struct Listener_140E673B0
{
    int nActive;                            // 0x00 (negative: as the list says)
    unsigned char a04[0x15C];
    void* pContext;                         // 0x160
    int nContext;                           // 0x168

    bool Register(ListenerList_140E673B0* pList, void* pContextIn, int nContextIn);
};

// 0x0000000140E673B0
bool Listener_140E673B0::Register(ListenerList_140E673B0* pList, void* pContextIn, int nContextIn)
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
        Delegate_1408DCC70 tCall = { this, sub_0000000140E67810 };
        sub_00000001408DCC70(&pList->tCalls, &tCall);
    }
    return true;
}
