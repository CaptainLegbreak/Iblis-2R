// Forwards its three arguments to 0x140FC1580 with the object's int at +0x08 as the fourth, and returns the second.

struct sub_0000000140FC1460_Object
{
    char _unk0x00[0x08];
    int nField08;                                    // +0x08
};

void sub_0000000140FC1580(sub_0000000140FC1460_Object* pObject, void* pArg1, void* pArg2, int nValue);   // 0x0000000140FC1580

// 0x0000000140FC1460
void* sub_0000000140FC1460(sub_0000000140FC1460_Object* pObject, void* pArg1, void* pArg2)
{
    sub_0000000140FC1580(pObject, pArg1, pArg2, pObject->nField08);
    return pArg1;
}
