#include <atomic>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CEA0(String_1400357E0* pString, unsigned long long nRequired);   // 0x000000014005CEA0

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140064800
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    __forceinline String_140064800(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
        unsigned long long nLength = 0;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x800000000000009AULL;
            sub_000000014005CEA0((String_1400357E0*)this, nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nCapacity = 0x800000000000009AULL;
            sub_000000014005CEA0((String_1400357E0*)this, 0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }

    __forceinline ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A layer resource: ready once its state reads 2.
struct Layer_140874970
{
    char pad0[4];
    std::atomic<unsigned char> nState;   // 0x04
};

struct Layers_140874970
{
    char pad0[0x708];
    Layer_140874970* pLayer0;       // 0x708
    Layer_140874970* pLayer1;       // 0x710
    Layer_140874970* pLayer2;       // 0x718
    Layer_140874970* pLayer3;       // 0x720
    Layer_140874970* pLayer4;       // 0x728
};

struct Key{const char*data;unsigned long long size;};
// Map node of named entries; the key sits at 0x20, the entry's state at 0xD8 and its layers at 0xE0.
struct Node_140876E90
{
    void* unused;
    Node_140876E90* right;
    Node_140876E90* left;
    unsigned long long flags;
    Key key;
    char pad30[0xD8 - 0x30];
    std::atomic<unsigned char> nState;   // 0xD8
    Layers_140874970* pLayers;      // 0xE0
};
extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30
Node_140876E90** sub_0000000140875F20(void*, Node_140876E90** out, const Key* key);   // 0x0000000140875F20

extern _RTL_SRWLOCK g_0000000141D5F8E0;   // 0x0000000141D5F8E0

// Holds a lock exclusively for its scope.
struct Lock_140874970
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_140874970(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_140874970() { ReleaseSRWLockExclusive(pLock); }
};

inline bool IsLoaded_140874970(Node_140876E90* pNode)
{
    return pNode->pLayers->pLayer0 && pNode->pLayers->pLayer1 && pNode->pLayers->pLayer2 && pNode->pLayers->pLayer3
        && pNode->pLayers->pLayer4 && pNode->pLayers->pLayer0->nState == 2 && pNode->pLayers->pLayer1->nState == 2
        && pNode->pLayers->pLayer2->nState == 2 && pNode->pLayers->pLayer3->nState == 2
        && pNode->pLayers->pLayer4->nState == 2;
}

// Tells whether the named entry is ready: loaded with all five layers in place, or marked done.
// 0x0000000140874970
bool sub_0000000140874970(const char* szName)
{
    if (!szName || !*szName)
        return false;

    {
        Lock_140874970 tLock(&g_0000000141D5F8E0);
        Node_140876E90* pNode;
        {
            String_140064800 tName(szName);
            void* pUnused;
            sub_0000000140875F20(pUnused, &pNode, (const Key*)&tName);
        }
        Node_140876E90* pEntry = pNode;
        if (pEntry == (Node_140876E90*)&g_0000000141C1DA30)
            return false;
        if (pEntry->nState == 1 && IsLoaded_140874970(pEntry))
            return true;
        if (pEntry->nState == 2)
            return true;
    }
    return false;
}
