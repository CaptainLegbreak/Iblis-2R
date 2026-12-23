class Obj_14149ABD0
{
public:
    virtual void Slot0();
    virtual void Slot1(void* p1, void* p2);
    virtual void Slot2();
    virtual void Slot3(void* p1, void* p2);
};

// 0x000000014149ABD0
void sub_000000014149ABD0(Obj_14149ABD0* pThis, void* p2, void* p3, void* p4, void* p5)
{
    pThis->Slot3(p4, p5);
    pThis->Slot1(p2, p3);
}
