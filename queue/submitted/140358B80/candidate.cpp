struct D2Owned140358B80Strc
{
    virtual ~D2Owned140358B80Strc();
};

struct D2Object140358B80Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    D2Owned140358B80Strc* pOwned;       // 0x10
};

// 0x0000000140358B80
void sub_0000000140358B80(D2Object140358B80Strc* pObject)
{
    delete pObject->pOwned;
}
