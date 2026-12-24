// Forwards the member at +0x08 and the referenced value to sub_0000000140BE3E90.

struct sub_0000000140BE5200_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

void sub_0000000140BE3E90(void* pMember, int nValue);   // 0x0000000140BE3E90

// 0x0000000140BE5200
void sub_0000000140BE5200(sub_0000000140BE5200_Object* pObject, const int* pValue)
{
    return sub_0000000140BE3E90(pObject->aMember, *pValue);
}
