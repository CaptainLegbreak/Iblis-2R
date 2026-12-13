struct Value_1406ABF90
{
    void* p0;                   // 0x00
    void* p8;                   // 0x08
    void* p10;                  // 0x10

    Value_1406ABF90() : p0(), p8(), p10() {}
};

void sub_0000000140105830(Value_1406ABF90* pValue, void* pSource);   // 0x0000000140105830
// iblis: differs this call site passes the source in rdx, so the second parameter is needed here

class Map_1406ABF90
{
public:
    void sub_00000001406AB7E0(void* pKey, Value_1406ABF90* pValue);   // 0x00000001406AB7E0
};

class Owner_1406ABF90
{
public:
    void* pVtbl;                // 0x00
    Map_1406ABF90 map;          // 0x08

    void sub_00000001406ABF90(void* pKey, void* pSource);
};

// Builds a value from the source and stores it under the key.
// 0x00000001406ABF90
void Owner_1406ABF90::sub_00000001406ABF90(void* pKey, void* pSource)
{
    Value_1406ABF90 tValue;
    sub_0000000140105830(&tValue, pSource);
    map.sub_00000001406AB7E0(pKey, &tValue);
}
