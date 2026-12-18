// Calls virtual +0x20 of the object kept at +0x20 with the second argument, and returns the second argument.

struct sub_000000014108C150_Target
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20(void* pValue);
};

struct sub_000000014108C150_Object
{
    char _unk0x00[0x20];
    sub_000000014108C150_Target* pTarget;            // +0x20
};

// 0x000000014108C150
void* sub_000000014108C150(sub_000000014108C150_Object* pObject, void* pValue)
{
    pObject->pTarget->vf20(pValue);
    return pValue;
}
