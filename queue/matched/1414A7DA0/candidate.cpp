struct sub_00000001414A7DA0_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* a1, int a2);
};

// 0x00000001414A7DA0
void sub_00000001414A7DA0(sub_00000001414A7DA0_Object* p1, void* p2)
{
    p1->Slot3(p2, 4294967295);
}
