struct D2Object14023EF00Strc
{
    int nMagic;                         // 0x00
    int n4;                             // 0x04
    void* p8;                           // 0x08
    void* p10;                          // 0x10
};

// Returns the payload of a record that carries the 0x01020304 signature.
// 0x000000014023EF00
void* sub_000000014023EF00(D2Object14023EF00Strc* pObject)
{
    if (pObject && pObject->nMagic == 0x1020304)
    {
        return pObject->p10;
    }
    return nullptr;
}
