struct Registry_1406156B0
{
    Registry_1406156B0();
    ~Registry_1406156B0();
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x00000001406156B0
Registry_1406156B0* sub_00000001406156B0()
{
    static Registry_1406156B0 s_registry;
    return &s_registry;
}
