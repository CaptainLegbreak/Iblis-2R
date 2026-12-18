// Forwards (base + nOffset, 0x140AA4010's value) to 0x140AA4370 for the member at +0x08; base is the value at +0x10.
// Written from the disassembly.

struct sub_0000000140AA3FC0_Object
{
    char _unk0x00[0x8];
    unsigned char aMember08[0x8];                    // +0x08
    unsigned int nBase;                              // +0x10
};

void* sub_0000000140AA4010(sub_0000000140AA3FC0_Object* pObject);   // 0x0000000140AA4010
void sub_0000000140AA4370(void* pMember, unsigned long long nPosition, void* pValue);   // 0x0000000140AA4370

// 0x0000000140AA3FC0
void sub_0000000140AA3FC0(sub_0000000140AA3FC0_Object* pObject, unsigned long long nOffset)
{
    void* pValue = sub_0000000140AA4010(pObject);
    sub_0000000140AA4370(pObject->aMember08, pObject->nBase + nOffset, pValue);
}
