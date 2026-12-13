struct Part_140CC37B0;

struct Object_140CC37B0
{
    char pad0[0x1A8];
    Part_140CC37B0* pFirst;    // 0x1A8
    Part_140CC37B0* pSecond;   // 0x1B0
    Part_140CC37B0* pThird;    // 0x1B8
};

void sub_0000000140D11B70(Object_140CC37B0* pObject);   // 0x0000000140D11B70
void sub_0000000140CC71B0(Part_140CC37B0* pPart);   // 0x0000000140CC71B0

// 0x0000000140CC37B0
void sub_0000000140CC37B0(Object_140CC37B0* pObject)
{
    sub_0000000140D11B70(pObject);
    sub_0000000140CC71B0(pObject->pFirst);
    sub_0000000140CC71B0(pObject->pSecond);
    sub_0000000140CC71B0(pObject->pThird);
}
