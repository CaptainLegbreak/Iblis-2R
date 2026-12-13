void sub_0000000140D9DE00(struct sub_0000000140DD4380_Object* pObject, bool bValue);   // 0x0000000140D9DE00

struct sub_0000000140DD4380_Object
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0();
};

// 0x0000000140DD4380
void sub_0000000140DD4380(sub_0000000140DD4380_Object* pObject, bool bValue)
{
    pObject->vB0();
    sub_0000000140D9DE00(pObject, bValue);
}
