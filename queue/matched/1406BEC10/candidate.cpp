struct sub_00000001406BEC10_Object;

void sub_00000001406C12E0(sub_00000001406BEC10_Object* pObject);   // 0x00000001406C12E0
void sub_00000001406AF8B0(sub_00000001406BEC10_Object* pObject);   // 0x00000001406AF8B0
// iblis: differs takes the object in rcx: this caller sets rcx before its tail call

struct sub_00000001406BEC10_Object
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void vB8();

    char unk0x08[0x1F8];    // +0x08
    int nState;             // +0x200
};

// 0x00000001406BEC10
void sub_00000001406BEC10(sub_00000001406BEC10_Object* pObject)
{
    if (pObject->nState == 5)
    {
        sub_00000001406C12E0(pObject);
    }
    pObject->vB8();
    sub_00000001406AF8B0(pObject);
}
