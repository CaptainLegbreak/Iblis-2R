struct D2Object1404EFA50Strc
{
    char pad0x00[0x14];
    int n14;                            // 0x14
    char pad0x18[0x2F0 - 0x18];
    bool b2F0;                          // 0x2F0
};

// 0x00000001404EFA50
bool sub_00000001404EFA50(D2Object1404EFA50Strc* pObject)
{
    return pObject->b2F0 || pObject->n14 == 0;
}
