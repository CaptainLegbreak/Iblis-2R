// Counts an insertion (+0x80), finds the bucket for the key (0x141B82640 on +0x18), adds the value there
// (0x141B824E0) and counts it in the bucket (+0x80). Written from the disassembly.

struct sub_0000000141B82950_Bucket
{
    char _unk0x00[0x80];
    unsigned long long nCount;                       // +0x80
};

struct sub_0000000141B82950_Object
{
    char _unk0x00[0x18];
    unsigned char aTable[0x68];                      // +0x18
    unsigned long long nCount;                       // +0x80
};

void* sub_0000000141B82640(void* pTable, void* pKey);   // 0x0000000141B82640
sub_0000000141B82950_Bucket* sub_0000000141B824E0(void* pSlot, void* pValue);   // 0x0000000141B824E0

// 0x0000000141B82950
void sub_0000000141B82950(sub_0000000141B82950_Object* pObject, void* pKey, void* pValue)
{
    ++pObject->nCount;
    void* pSlot = sub_0000000141B82640(pObject->aTable, pKey);
    ++sub_0000000141B824E0(pSlot, pValue)->nCount;
}
