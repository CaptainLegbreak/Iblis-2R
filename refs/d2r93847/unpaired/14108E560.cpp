// Notifies the interface at +0x20 of the owner (+0x10) through its virtual at +0x98, then stores the value at
// +0x28. Written from the disassembly.

struct sub_000000014108E560_Interface
{
    virtual void Virtual000();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Notify();
};

struct sub_000000014108E560_Owner
{
    char _unk0x00[0x20];
    sub_000000014108E560_Interface tInterface;            // +0x20
};

struct sub_000000014108E560_Object
{
    char _unk0x00[0x10];
    sub_000000014108E560_Owner* pOwner;                   // +0x10
    char _unk0x18[0x10];
    void* pValue;                                    // +0x28
};

// 0x000000014108E560
void sub_000000014108E560(sub_000000014108E560_Object* pObject, void* pValue)
{
    pObject->pOwner->tInterface.Notify();
    pObject->pValue = pValue;
}
