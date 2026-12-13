struct Object_140ADC670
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Attach(void* pOwner);   // 0xB8
    unsigned char aUnknown08[0x134];
    int nId;   // 0x13C
};

struct Factory_140ADC670
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Object_140ADC670* Create(const int* pId);   // 0x20
};

// Creates an object for the id, stamps the id on it and attaches it to the owner.
// 0x0000000140ADC670
Object_140ADC670* sub_0000000140ADC670(Factory_140ADC670* pFactory, void* pOwner, const int* pId)
{
    Object_140ADC670* pObject = pFactory->Create(pId);
    if (pObject)
    {
        pObject->nId = *pId;
        pObject->Attach(pOwner);
    }
    return pObject;
}
