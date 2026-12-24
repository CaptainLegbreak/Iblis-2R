struct Device_1409C65E0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Copy(void* pTo, unsigned long long nToOffset, void* pFrom, unsigned long long nFromOffset, unsigned long long nSize);   // vtable slot 0x78
};
struct Resource_1409C65E0
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
};
struct Region_1409C65E0
{
    unsigned int nFrom;                     // 0x00
    unsigned int nTo;                       // 0x04
    unsigned int nSize;                     // 0x08
};
struct Object_1409C65E0
{
    char pad00[0x30];
    Device_1409C65E0* pDevice;              // 0x30
    void* p38;                              // 0x38
    void* pPending;                         // 0x40
};
void sub_00000001409C5EB0(void* pObject);   // 0x00000001409C5EB0

// Flushes anything pending, then has the device copy a region from one resource to another.
// 0x00000001409C65E0
void sub_00000001409C65E0(Object_1409C65E0* pObject, Resource_1409C65E0* pFrom, Resource_1409C65E0* pTo, const Region_1409C65E0* pRegion)
{
    if (pObject->pPending)
        sub_00000001409C5EB0(pObject);
    pObject->pDevice->Copy(pTo->pData, pRegion->nTo, pFrom->pData, pRegion->nFrom, pRegion->nSize);
}
