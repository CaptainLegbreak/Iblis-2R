// Calls virtual +0x78 of the object kept at +0x20 with the second argument, and returns the second argument.

struct sub_000000014108C7F0_Target
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78(void* pValue);
};

struct sub_000000014108C7F0_Object
{
    char _unk0x00[0x20];
    sub_000000014108C7F0_Target* pTarget;            // +0x20
};

// 0x000000014108C7F0
void* sub_000000014108C7F0(sub_000000014108C7F0_Object* pObject, void* pValue)
{
    pObject->pTarget->vf78(pValue);
    return pValue;
}
