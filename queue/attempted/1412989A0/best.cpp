struct UnknownFieldList_1412989A0
{
    void* pData;
    unsigned long long nSize;
};

struct UnknownFieldSet_1412989A0
{
    UnknownFieldList_1412989A0* pFields;
};

struct Item_1412989A0;

int sub_0000000141199B20(const Item_1412989A0* pItem);   // 0x0000000141199B20
int sub_0000000140AACB50(const void* pField);   // 0x0000000140AACB50
int sub_0000000140A6CFB0(const UnknownFieldSet_1412989A0* pUnknownFields);   // 0x0000000140A6CFB0

struct Message_1412989A0
{
    void* pVtbl;                            // 0x00
    unsigned char aField08[0x28];           // 0x08
    UnknownFieldSet_1412989A0 tUnknownFields;   // 0x30
    unsigned int nHasBits;                  // 0x38
    int nCachedSize;                        // 0x3C
    Item_1412989A0** ppItems;               // 0x40
    int nItems;                             // 0x48
};

// protobuf ByteSize: one tag byte and the size of each repeated item, the field at +0x08, then the unknown fields.
// 0x00000001412989A0
int sub_00000001412989A0(Message_1412989A0* pMessage)
{
    int nTotal = 1 * pMessage->nItems;
    for (int i = 0; i < pMessage->nItems; i++)
    {
        nTotal += sub_0000000141199B20(pMessage->ppItems[i]);
    }
    nTotal += sub_0000000140AACB50(pMessage->aField08);
    if (pMessage->tUnknownFields.pFields != nullptr && pMessage->tUnknownFields.pFields->nSize != 0)
    {
        nTotal += sub_0000000140A6CFB0(&pMessage->tUnknownFields);
    }
    pMessage->nCachedSize = nTotal;
    return nTotal;
}
