struct Object_1405BAEC0;
Object_1405BAEC0* sub_00000001405BAEC0();   // 0x00000001405BAEC0
struct Object_14050B210;
Object_14050B210* sub_000000014050B210();   // 0x000000014050B210

// 0x00000001405B6A70
void* sub_00000001405B6A70(unsigned long long nIndex)
{
    void* aObjects[2];
    aObjects[0] = ((void*)sub_00000001405BAEC0());
    aObjects[1] = sub_000000014050B210();
    return aObjects[nIndex];
}
