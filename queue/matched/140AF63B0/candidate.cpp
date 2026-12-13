struct sub_0000000140AF63B0_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* a1, void* a2, char* a3);
};

// 0x0000000140AF63B0
void sub_0000000140AF63B0(sub_0000000140AF63B0_Object* p1, void* p2, void* p3, char* p4)
{
    *(int*)(p4 + 0x0) = 4294967170;
    p1->Slot3(p2, p3, p4);
}
