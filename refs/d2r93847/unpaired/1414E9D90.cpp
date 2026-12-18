struct D2RLoadingStrc;

bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_00000001414EA020(void* pObject);   // 0x00000001414EA020
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x00000001414E9D90
void sub_00000001414E9D90(void* pObject)
{
    if (sub_0000000140077E10())
    {
        sub_00000001414EA020(pObject);
    }

    sub_0000000140856C70((D2RLoadingStrc*)pObject);
}
