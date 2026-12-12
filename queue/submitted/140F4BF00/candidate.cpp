class sub_0000000140F4BF00_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x0000000140F4BF00
void sub_0000000140F4BF00(char* pThis)
{
    ((sub_0000000140F4BF00_Iface*)(pThis + 0x1C8))->Slot1();
}
