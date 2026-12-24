void sub_0000000140D32970(void* pTarget, int nFirst, int nSecond, int nThird);   // 0x0000000140D32970
struct Handler_0000000140D64430
{
    virtual void Slot0();
    virtual void Handle(void* pTarget);
};
struct Object_0000000140D64430 { char pad0[0x88]; Handler_0000000140D64430* pHandler; };

// 0x0000000140D64430
int sub_0000000140D64430(Object_0000000140D64430* pObject, void* pTarget)
{
    sub_0000000140D32970(pTarget, 0, 0x20, 0x78);
    pObject->pHandler->Handle(pTarget);
    return 0;
}
