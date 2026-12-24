struct Value_14063C7D0
{
    void* p0;                   // 0x00
    void* p8;                   // 0x08
    void* p10;                  // 0x10

    Value_14063C7D0() : p0(), p8(), p10() {}
};

void sub_00000001400E9180(Value_14063C7D0* pValue, void* pSource);   // 0x00000001400E9180
// iblis: differs this call site passes the source in rdx, so the second parameter is needed here

class Map_14063C7D0
{
public:
    void sub_000000014063C020(void* pKey, Value_14063C7D0* pValue);   // 0x000000014063C020
};

class Owner_14063C7D0
{
public:
    void* pVtbl;                // 0x00
    Map_14063C7D0 map;          // 0x08

    void sub_000000014063C7D0(void* pKey, void* pSource);
};

// Builds a value from the source and stores it under the key.
// 0x000000014063C7D0
void Owner_14063C7D0::sub_000000014063C7D0(void* pKey, void* pSource)
{
    Value_14063C7D0 tValue;
    sub_00000001400E9180(&tValue, pSource);
    map.sub_000000014063C020(pKey, &tValue);
}
