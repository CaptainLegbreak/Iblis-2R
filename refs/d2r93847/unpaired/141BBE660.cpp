// Calls virtual +0x18 of the object kept at +0x8 with the second argument, and returns the second argument.

struct sub_0000000141BBE660_Target
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18(void* pValue);
};

struct sub_0000000141BBE660_Object
{
    char _unk0x00[0x8];
    sub_0000000141BBE660_Target* pTarget;            // +0x8
};

// 0x0000000141BBE660
void* sub_0000000141BBE660(sub_0000000141BBE660_Object* pObject, void* pValue)
{
    pObject->pTarget->vf18(pValue);
    return pValue;
}
