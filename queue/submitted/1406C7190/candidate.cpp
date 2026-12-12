class sub_00000001406C7190_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x00000001406C7190
void sub_00000001406C7190(char* pThis)
{
    ((sub_00000001406C7190_Iface*)(pThis + 0xB0))->Slot1();
}
