// 0x0000000140F11380  hands the value at +0x00 to the registry's interface (slot 28) and to the listener at +0x08's +0x20
// D2R-only: the record 0x140E289B0 returns holds an interface at +0x10; its virtual at +0xE0 gets the value, then
// the interface embedded at +0x20 of the object at +0x08 gets it through its first virtual.

struct sub_0000000140F11380_Interface
{
    virtual void Slot00(void* pValue);
};

struct sub_0000000140F11380_Registry
{
    void* pVirtuals[28];
    void* pVirtualE0;
};

struct sub_0000000140F11380_RegistryObject
{
    sub_0000000140F11380_Registry* pVTable;            // +0x00
};

struct sub_0000000140F11380_Record
{
    char _unk0x00[0x10];
    sub_0000000140F11380_RegistryObject* pRegistry;    // +0x10
};

struct sub_0000000140F11380_Owner
{
    char _unk0x00[0x20];
    sub_0000000140F11380_Interface tListener;          // +0x20
};

struct sub_0000000140F11380_Object
{
    void* pValue;                                      // +0x00
    sub_0000000140F11380_Owner* pOwner;                // +0x08
};

void* sub_0000000140E289B0();   // 0x0000000140E289B0

typedef void (*sub_0000000140F11380_Fn)(sub_0000000140F11380_RegistryObject* pThis, void* pValue);

// 0x0000000140F11380
void sub_0000000140F11380(sub_0000000140F11380_Object* pObject)
{
    sub_0000000140F11380_RegistryObject* pRegistry = ((sub_0000000140F11380_Record*)sub_0000000140E289B0())->pRegistry;
    ((sub_0000000140F11380_Fn)pRegistry->pVTable->pVirtualE0)(pRegistry, pObject->pValue);
    pObject->pOwner->tListener.Slot00(pObject->pValue);
}
