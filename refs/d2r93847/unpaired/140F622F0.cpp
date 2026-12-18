// Destroys the 16-byte elements [+0x38, +0x38 + count) (0x1401CD620 with the byte flag) and zeroes the count at
// +0x40. Written from the disassembly.

struct sub_0000000140F622F0_Element
{
    unsigned char aData[0x10];
};

struct sub_0000000140F622F0_Object
{
    char _unk0x00[0x38];
    sub_0000000140F622F0_Element* pData;             // +0x38
    unsigned long long nCount;                       // +0x40
};

struct sub_0000000140F622F0_Tag
{
};

void sub_00000001401CD620(sub_0000000140F622F0_Element* pFirst, sub_0000000140F622F0_Element* pLast, sub_0000000140F622F0_Tag tTag);   // 0x00000001401CD620

// 0x0000000140F622F0
void sub_0000000140F622F0(sub_0000000140F622F0_Object* pObject)
{
    sub_00000001401CD620(pObject->pData, pObject->pData + pObject->nCount, sub_0000000140F622F0_Tag());
    pObject->nCount = 0;
}
