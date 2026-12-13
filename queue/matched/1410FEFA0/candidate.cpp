struct Iface_1410FEFA0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
};

struct Owner_1410FEFA0 { char pad[0x48]; Iface_1410FEFA0* pChild; };

// 0x00000001410FEFA0
void sub_00000001410FEFA0(Owner_1410FEFA0* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v15();
}
