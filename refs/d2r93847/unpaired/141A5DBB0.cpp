// Calls virtual +0x18 of the object kept at +0x08 with the second argument, and returns the second argument.

struct sub_0000000141A5DBB0_Target
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18(void* pValue);
};

struct sub_0000000141A5DBB0_Object
{
    void* pVTable;                                   // +0x00
    sub_0000000141A5DBB0_Target* pTarget;            // +0x08
};

// 0x0000000141A5DBB0
void* sub_0000000141A5DBB0(sub_0000000141A5DBB0_Object* pObject, void* pValue)
{
    pObject->pTarget->vf18(pValue);
    return pValue;
}
