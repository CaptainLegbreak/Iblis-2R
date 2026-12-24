typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
inline void* operator new(unsigned long long nSize)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, 8, 0) : sub_00000001407E2F70(nSize, 8, 0);
}

struct Block_14093C0B0
{
    float aValues[6];
};
typedef __declspec(align(16)) Block_14093C0B0 AlignedBlock_140F0CDB0;
extern AlignedBlock_140F0CDB0 g_0000000141F96560;   // 0x0000000141F96560
struct Array_140F0C930
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    Array_140F0C930() : pData(nullptr), nSize(0), nCapacity(0) {}
};
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
extern const char g_00000001417AFCE0[];   // 0x00000001417AFCE0
struct Box_1409320F0 { Block_14093C0B0 tBlock; };
void sub_00000001409320F0(Box_1409320F0* pBox, const Box_1409320F0& tOther);   // 0x00000001409320F0
struct Interface_140F0C930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
};
struct Base_140F0C930
{
    const char* pVtbl;                      // 0x00
    Block_14093C0B0 tBlock;                 // 0x08
    __forceinline Base_140F0C930() : pVtbl(g_000000014173CBA8), tBlock(g_0000000141F96560) {}
};
struct Middle_140F0C930 : Base_140F0C930
{
    __forceinline Middle_140F0C930() { pVtbl = g_00000001417AFCE0; }
};
struct Owner_140F0CDB0 : Middle_140F0C930
{
    int n20;                                // 0x20
    Array_140F0C930 t28;                    // 0x28
    unsigned int nEntries;                  // 0x38
    Array_140F0C930 tEntries;               // 0x40
    Array_140F0C930 t50;                    // 0x50
    Array_140F0C930 tItems;                 // 0x60
    __forceinline Owner_140F0CDB0() : n20(0), nEntries(0) {}
    __forceinline void Release() { reinterpret_cast<Interface_140F0C930*>(this)->Release(); }
    bool sub_0000000140F0CE60(void* pSource, void* pManager);   // 0x0000000140F0CE60
};
struct List_140F0E000
{
    unsigned int nCount;                    // 0x00
    Owner_140F0CDB0** pData;                // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
bool sub_0000000140F0E000(List_140F0E000* pList, unsigned int nCount);   // 0x0000000140F0E000
struct sub_0000000140F0CDA0_Value { int nValue; };
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498

struct Class_140F0C930 { char unk00[8]; int nId; };
struct Mesh_140F0C930 { char unk00[0x74]; unsigned int n74; __forceinline bool IsEmpty() const { return n74 == 0; } };
struct Source_140F0C930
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
    virtual Mesh_140F0C930* GetFallback();  // 0x50
    virtual void Slot11();
    virtual Mesh_140F0C930* GetMesh();      // 0x60
    Class_140F0C930* pClass;                // 0x08
    Box_1409320F0 tBox;                     // 0x10
};
struct Lock_140F0C930
{
    CRITICAL_SECTION* pLock;
    __forceinline Lock_140F0C930(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Lock_140F0C930() { LeaveCriticalSection(pLock); }
};
struct Pool_140F0C930
{
    char unk00[0x10];
    CRITICAL_SECTION tLock;                 // 0x10
    unsigned int nUsed;                     // 0x38
    List_140F0E000 tList;                   // 0x40

    __forceinline Owner_140F0CDB0* TakeSlot()
    {
        if (!tList.pData[nUsed])
            tList.pData[nUsed] = new Owner_140F0CDB0;
        return tList.pData[nUsed++];
    }
    __forceinline Owner_140F0CDB0* Take()
    {
        Lock_140F0C930 tScope(&tLock);
        if (sub_0000000140F0E000(&tList, nUsed + 1))
        {
            if (Owner_140F0CDB0* pSlot = TakeSlot())
                return pSlot;
        }
        return nullptr;
    }
    Owner_140F0CDB0* sub_0000000140F0C930(Source_140F0C930* pSource);
};

// 0x0000000140F0C930
Owner_140F0CDB0* Pool_140F0C930::sub_0000000140F0C930(Source_140F0C930* pSource)
{
    Mesh_140F0C930* pMesh = pSource->GetMesh();
    Mesh_140F0C930* pFallback = pSource->GetFallback();
    if (g_0000000141EBB498.nValue != pSource->pClass->nId)
        return nullptr;
    const unsigned int nCount = pMesh->n74;
    Mesh_140F0C930* pUsed = nCount == 0 ? pFallback : pMesh;
    Owner_140F0CDB0* pNew = Take();
    if (!pNew)
        return nullptr;
    if (!pNew->sub_0000000140F0CE60(pUsed, this))
    {
        pNew->Release();
        return nullptr;
    }
    sub_00000001409320F0(reinterpret_cast<Box_1409320F0*>(&pNew->tBlock), pSource->tBox);
    return pNew;
}
