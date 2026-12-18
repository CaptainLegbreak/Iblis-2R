// Fills a 0x80-byte record through the object's virtual function at +0x50 and runs 0x140B69830 on the result.

struct sub_0000000140B81020_Record
{
    long long nValue0x00;                // +0x00
    long long nValue0x08;                // +0x08
    long long nValue0x10;                // +0x10
    long long nValue0x18;                // +0x18
    long long nValue0x20;                // +0x20
    long long nValue0x28;                // +0x28
    long long nValue0x30;                // +0x30
    long long nValue0x38;                // +0x38
    long long nValue0x40;                // +0x40
    long long nValue0x48;                // +0x48
    long long nValue0x50;                // +0x50
    long long nValue0x58;                // +0x58
    long long nValue0x60;                // +0x60
    long long nValue0x68;                // +0x68
    long long nValue0x70;                // +0x70
    long long nValue0x78;                // +0x78

    sub_0000000140B81020_Record() {}
};

struct sub_0000000140B81020_Object;

struct sub_0000000140B81020_VTable
{
    void* pfUnknown[0xA];                                                                                  // +0x00
    void* (*pfFill)(sub_0000000140B81020_Object* pThis, sub_0000000140B81020_Record* pRecord);             // +0x50
};

struct sub_0000000140B81020_Object
{
    sub_0000000140B81020_VTable* pVTable;            // +0x00
};

void sub_0000000140B69830(void* pValue);   // 0x0000000140B69830

// 0x0000000140B81020
void sub_0000000140B81020(sub_0000000140B81020_Object* pObject)
{
    sub_0000000140B81020_Record tRecord;
    sub_0000000140B69830(pObject->pVTable->pfFill(pObject, &tRecord));
}
