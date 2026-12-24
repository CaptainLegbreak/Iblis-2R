struct D2Owned140358B80Strc
{
    virtual ~D2Owned140358B80Strc();
};

struct D2Object14030D960Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    D2Owned140358B80Strc* pOwned;       // 0x10
};

// 0x000000014030D960
void sub_000000014030D960(D2Object14030D960Strc* pObject)
{
    delete pObject->pOwned;
}
