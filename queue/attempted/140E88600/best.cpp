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
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
inline void* operator new(unsigned long long nSize)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, 8, 0) : sub_0000000140771E50(nSize, 8, 0);
}

struct Block_1408CA840
{
    float aValues[6];
};
typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_140E88A80;
extern AlignedBlock_140E88A80 g_0000000141EA7150;   // 0x0000000141EA7150
struct Array_140E88600
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    Array_140E88600() : pData(nullptr), nSize(0), nCapacity(0) {}
};
extern const char g_000000014164FF38[];   // 0x000000014164FF38
extern const char g_00000001416C26E0[];   // 0x00000001416C26E0
struct Box_1408C0880 { Block_1408CA840 tBlock; };
void sub_00000001408C0880(Box_1408C0880* pBox, const Box_1408C0880& tOther);   // 0x00000001408C0880
struct Interface_140E88600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
};
struct Base_140E88600
{
    const char* pVtbl;                      // 0x00
    Block_1408CA840 tBlock;                 // 0x08
    __forceinline Base_140E88600() : pVtbl(g_000000014164FF38), tBlock(g_0000000141EA7150) {}
};
struct Middle_140E88600 : Base_140E88600
{
    __forceinline Middle_140E88600() { pVtbl = g_00000001416C26E0; }
};
struct Owner_140E88A80 : Middle_140E88600
{
    int n20;                                // 0x20
    Array_140E88600 t28;                    // 0x28
    unsigned int nEntries;                  // 0x38
    Array_140E88600 tEntries;               // 0x40
    Array_140E88600 t50;                    // 0x50
    Array_140E88600 tItems;                 // 0x60
    __forceinline Owner_140E88A80() : n20(0), nEntries(0) {}
    __forceinline void Release() { reinterpret_cast<Interface_140E88600*>(this)->Release(); }
    bool sub_0000000140E88B30(void* pSource, void* pManager);   // 0x0000000140E88B30
};
struct List_140E89CD0
{
    unsigned int nCount;                    // 0x00
    Owner_140E88A80** pData;                // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
bool sub_0000000140E89CD0(List_140E89CD0* pList, unsigned int nCount);   // 0x0000000140E89CD0
struct sub_0000000140E88A70_Value { int nValue; };
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Class_140E88600 { char unk00[8]; int nId; };
struct Mesh_140E88600 { char unk00[0x74]; unsigned int n74; __forceinline bool IsEmpty() const { return n74 == 0; } };
struct Source_140E88600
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
    virtual Mesh_140E88600* GetFallback();  // 0x50
    virtual void Slot11();
    virtual Mesh_140E88600* GetMesh();      // 0x60
    Class_140E88600* pClass;                // 0x08
    Box_1408C0880 tBox;                     // 0x10
};
struct Lock_140E88600
{
    CRITICAL_SECTION* pLock;
    __forceinline Lock_140E88600(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Lock_140E88600() { LeaveCriticalSection(pLock); }
};
struct Pool_140E88600
{
    char unk00[0x10];
    CRITICAL_SECTION tLock;                 // 0x10
    unsigned int nUsed;                     // 0x38
    List_140E89CD0 tList;                   // 0x40

    __forceinline Owner_140E88A80* TakeSlot()
    {
        if (!tList.pData[nUsed])
            tList.pData[nUsed] = new Owner_140E88A80;
        return tList.pData[nUsed++];
    }
    __forceinline Owner_140E88A80* Take()
    {
        Lock_140E88600 tScope(&tLock);
        if (sub_0000000140E89CD0(&tList, nUsed + 1))
        {
            if (Owner_140E88A80* pSlot = TakeSlot())
                return pSlot;
        }
        return nullptr;
    }
    Owner_140E88A80* sub_0000000140E88600(Source_140E88600* pSource);
};

// 0x0000000140E88600
Owner_140E88A80* Pool_140E88600::sub_0000000140E88600(Source_140E88600* pSource)
{
    Mesh_140E88600* pMesh = pSource->GetMesh();
    Mesh_140E88600* pFallback = pSource->GetFallback();
    if (g_0000000141DCC0C4.nValue != pSource->pClass->nId)
        return nullptr;
    const unsigned int nCount = pMesh->n74;
    Mesh_140E88600* pUsed = nCount == 0 ? pFallback : pMesh;
    Owner_140E88A80* pNew = Take();
    if (!pNew)
        return nullptr;
    if (!pNew->sub_0000000140E88B30(pUsed, this))
    {
        pNew->Release();
        return nullptr;
    }
    sub_00000001408C0880(reinterpret_cast<Box_1408C0880*>(&pNew->tBlock), pSource->tBox);
    return pNew;
}
