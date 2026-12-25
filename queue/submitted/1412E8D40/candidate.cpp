struct Data_1412E8D40
{
    char aUnknown00[0x70];
    unsigned short nValue;                  // 0x70
};
struct Object_1412E8D40
{
    void* pVtbl;                            // 0x00
    Data_1412E8D40* pData;                  // 0x08

    void Clear();
};

// Sets the value back to zero.
// 0x00000001412E8D40
void Object_1412E8D40::Clear()
{
    pData->nValue = 0;
}
