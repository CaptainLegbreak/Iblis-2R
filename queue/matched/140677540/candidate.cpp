class sub_0000000140677540_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
};

// 0x0000000140677540
void sub_0000000140677540(char* pThis)
{
    ((sub_0000000140677540_Iface*)(pThis + 0x570))->Slot1();
}
