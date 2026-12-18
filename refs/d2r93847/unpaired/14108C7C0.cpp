// Calls virtual +0x30 of the object kept at +0x20 with the second argument, and returns the second argument.

struct sub_000000014108C7C0_Target
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30(void* pValue);
};

struct sub_000000014108C7C0_Object
{
    char _unk0x00[0x20];
    sub_000000014108C7C0_Target* pTarget;            // +0x20
};

// 0x000000014108C7C0
void* sub_000000014108C7C0(sub_000000014108C7C0_Object* pObject, void* pValue)
{
    pObject->pTarget->vf30(pValue);
    return pValue;
}
