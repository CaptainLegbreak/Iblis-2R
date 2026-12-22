// Constructor of a manager: clears every field, then makes one numbered object per pointer in the global configuration's list.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* p) { return p; }

struct Raw_1409CA100
{
    int nKind;                              // 0x00
    int nId;                                // 0x04
    void* pData;                            // 0x08
};
struct Handle_1409CA100 : Raw_1409CA100
{
    Handle_1409CA100() : Raw_1409CA100() { nId = 0; pData = nullptr; }
};
struct Array_1409CA100
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
};
struct Object_1409CCB20
{
    int nIndex;                             // 0x00
    Handle_1409CA100 tHandle;               // 0x08
    Array_1409CA100 t18, t30, t48, t60;     // 0x18
    Object_1409CCB20(int nNumber) : nIndex(nNumber), tHandle() {}
};
struct Deleter_1409CCB20
{
    void operator()(Object_1409CCB20* pObject) const;   // 0x00000001409CCB20
};
struct Owner_1409CC810
{
    Object_1409CCB20* pObject;              // 0x00
    void Reset(Object_1409CCB20* pNew)
    {
        Object_1409CCB20* pOld = pObject;
        pObject = pNew;
        if (pOld)
            (*static_cast<const Deleter_1409CCB20*>(nullptr))(pOld);   // non-original: the image leaves the empty deleter's this unset
    }
};
struct Vector_1409CC810
{
    Owner_1409CC810* pData = nullptr;       // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity = 0;       // 0x10
    void Resize(unsigned long long nNewSize);   // 0x00000001409CC810
};
struct Config_1409CA100
{
    char unk0x00[0x18];
    void** ppItems;                         // 0x18
    unsigned long long nItems;              // 0x20
};
extern Config_1409CA100* g_00000001419ADDE0;   // 0x00000001419ADDE0
extern const char g_0000000141761930[];   // 0x0000000141761930

struct Base_1409CA100
{
    const void* pVtbl;                      // 0x000
    int n008;                               // 0x008
    Base_1409CA100() { n008 = 0; pVtbl = g_0000000141761930; }
};
struct Manager_1409CA100 : Base_1409CA100
{
    Array_1409CA100 a010[3];                // 0x010
    bool b058 = false;                      // 0x058
    void* p060 = nullptr;                   // 0x060
    void* p068 = nullptr;                   // 0x068
    void* p070 = nullptr;                   // 0x070
    void* p078 = nullptr;                   // 0x078
    void* p080 = nullptr;                   // 0x080
    void* p088 = nullptr;                   // 0x088
    void* p090 = nullptr;                   // 0x090
    void* p098 = nullptr;                   // 0x098
    void* p0A0 = nullptr;                   // 0x0A0
    void* p0A8 = nullptr;                   // 0x0A8
    Handle_1409CA100 t0B0;                  // 0x0B0
    Array_1409CA100 t0C0;                   // 0x0C0
    Array_1409CA100 t0D8;                   // 0x0D8
    Array_1409CA100 t0F0;                   // 0x0F0
    Array_1409CA100 t108;                   // 0x108
    Array_1409CA100 t120;                   // 0x120
    Array_1409CA100 t138;                   // 0x138
    Array_1409CA100 t150;                   // 0x150
    Array_1409CA100 t168;                   // 0x168
    int n180 = 0;                           // 0x180
    void* p188 = nullptr;                   // 0x188
    Array_1409CA100 t190;                   // 0x190
    Vector_1409CC810 tObjects;              // 0x1A8

    Manager_1409CA100();
    __forceinline Manager_1409CA100(Config_1409CA100* pConfig)
        : t0B0()
    {
        int nIndex = 0;
        tObjects.Resize(pConfig->nItems);
        for (void** p = pConfig->ppItems, ** pEnd = pConfig->ppItems + pConfig->nItems; p != pEnd; ++p)
        {
            if (*p)
            {
                void* pMemory = GetAllocator()->Allocate(sizeof(Object_1409CCB20), 0x10);
                tObjects.pData[nIndex].Reset(!pMemory ? nullptr : new (pMemory) Object_1409CCB20(nIndex));
            }
            ++nIndex;
        }
    }
};

// 0x00000001409CA100
Manager_1409CA100::Manager_1409CA100()
    : Manager_1409CA100(g_00000001419ADDE0)
{
}
