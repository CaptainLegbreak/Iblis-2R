struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

void sub_0000000140A37810(char* pThis);   // 0x0000000140A37810
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

class Device_140A324C0
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void Bind(unsigned int nSlot, void* pHandle);   // +0x100
};

struct Binding_140A324C0
{
    char pad00[0x20];
    void* pHandle;                       // 0x20
    char pad28[8];
    unsigned int nRefs;                  // 0x30
    char pad34[0x14];
    Resource_140A2F2A0** ppRefs;         // 0x48
};

// The context as seen from its interface 0x20 bytes in (device at context+0x30, pending at +0x40, tracker at +0x58).
struct ContextView_140A324C0
{
    char pad00[0x10];
    Device_140A324C0* pDevice;           // 0x10
    char pad18[8];
    void* pPending;                      // 0x20
    char pad28[0x10];
    void* pTracker;                      // 0x38
};

// Binds a resource set at a slot (flushing pending work first) and records each live resource with the tracker.
// Entered through the interface that sits 0x20 bytes into the context.
// 0x0000000140A324C0
void sub_0000000140A324C0(ContextView_140A324C0* pThis, unsigned int nSlot, Binding_140A324C0* pBinding)
{
    if (pThis->pPending)
        sub_0000000140A37810(reinterpret_cast<char*>(pThis) - 0x20);
    pThis->pDevice->Bind(nSlot, pBinding->pHandle);
    for (unsigned int i = 0; i < pBinding->nRefs; ++i)
    {
        Resource_140A2F2A0* pRef = pBinding->ppRefs[i];
        if (pRef && pRef->pData)
            sub_0000000140A1EA30(pThis->pTracker, pRef);
    }
}
