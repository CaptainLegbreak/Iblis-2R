// iblis: std:c++17
// prepares a draw: copies its state, lists its parts, and notes its number when every part is ready
#include <new>
struct IMemory_14082C020
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14082C020* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef const struct Part_14082C020* Entry_14082C020;

struct Vector_14082C020
{
    Entry_14082C020* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_14082C020& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Entry_14082C020* p, Entry_14082C020* pEnd, Entry_14082C020* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_14082C020* const pNew = static_cast<Entry_14082C020*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14082C020), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_14082C020& tValue);
};

__forceinline void Vector_14082C020::PushBack(const Entry_14082C020& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14082C020* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct Texture_14082C020
{
    char a00[0xC8];                         // 0x00
    volatile unsigned char nState;          // 0xC8
};
struct Part_14082C020
{
    char a00[0x50];                         // 0x00
    Texture_14082C020* pTexture;                    // 0x50
    short n58;                              // 0x58
    short nKind;                            // 0x5A
    char a5C[0xA4];                         // 0x5C
};
struct State_14082C020
{
    unsigned long long a00[10];             // 0x00
};
struct Source_14082C020
{
    State_14082C020 tState;                         // 0x000
    const Part_14082C020* pParts;                   // 0x050
    unsigned long long nParts;              // 0x058
    char a060[0x110];                       // 0x060
    char aExtra[0x10];                      // 0x170
    bool b180;                              // 0x180
    bool b181;                              // 0x181
};
struct Draw_14082C020
{
    State_14082C020 tState;                         // 0x00
    Vector_14082C020 tParts;                              // 0x50
    void* p68;                              // 0x68
    const char* pExtra;                     // 0x70
    bool b78;                               // 0x78
    bool b79;                               // 0x79
};
struct Numbers_14082C020
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void sub_00000001400AD4E0(unsigned long long nWanted);   // 0x00000001400AD4E0
    __forceinline void Add(int n)
    {
        if (nSize == nCapacity)
            sub_00000001400AD4E0(nCapacity + 1);
        pData[nSize] = n;
        ++nSize;
    }
};

// 0x000000014082C020
bool Prepare(Numbers_14082C020** ppReady, int nNumber, const Source_14082C020* pSource, Draw_14082C020* pDraw)
{ Draw_14082C020* c_pDraw = pDraw; Draw_14082C020*& l_pDraw = c_pDraw;
    l_pDraw->tState = pSource->tState;
    for (const Part_14082C020 *p = pSource->pParts, *pEnd = pSource->pParts + pSource->nParts; p != pEnd; ++p)
    {
        const Part_14082C020* const pPart = p;
        l_pDraw->tParts.PushBack(pPart);
    }
    l_pDraw->b78 = pSource->b180;
    l_pDraw->pExtra = pSource->aExtra;
    l_pDraw->b79 = pSource->b181;
    for (const Part_14082C020 **pp = l_pDraw->tParts.pData, **ppEnd = l_pDraw->tParts.pData + l_pDraw->tParts.nSize; pp != ppEnd; ++pp)
        if ((*pp)->nKind == 5 && (*pp)->pTexture && (*pp)->pTexture->nState != 4)
            return true;
    Numbers_14082C020* const pReady = *ppReady;
    pReady->Add(nNumber);
    return true;
}
