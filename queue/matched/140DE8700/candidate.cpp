void sub_0000000140DB6C40(void* pTarget, int nFirst, int nSecond, int nThird);   // 0x0000000140DB6C40
struct Handler_0000000140DE8700
{
    virtual void Slot0();
    virtual void Handle(void* pTarget);
};
struct Object_0000000140DE8700 { char pad0[0x88]; Handler_0000000140DE8700* pHandler; };

// 0x0000000140DE8700
int sub_0000000140DE8700(Object_0000000140DE8700* pObject, void* pTarget)
{
    sub_0000000140DB6C40(pTarget, 0, 0x20, 0x78);
    pObject->pHandler->Handle(pTarget);
    return 0;
}
