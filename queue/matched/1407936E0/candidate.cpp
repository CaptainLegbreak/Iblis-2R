struct sub_00000001407936E0_Object
{
    virtual void v00(); virtual void v08(); virtual void v10();
    virtual void* Get18();
    virtual void v20(); virtual void v28();
    virtual void* Get30();
};

// 0x00000001407936E0
bool sub_00000001407936E0(sub_00000001407936E0_Object* pObject)
{
    void* pFirst = pObject->Get18();
    return pFirst == pObject->Get30();
}
