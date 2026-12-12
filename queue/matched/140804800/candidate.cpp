struct sub_0000000140804800_Object
{
    virtual void v00(); virtual void v08(); virtual void v10();
    virtual void* Get18();
    virtual void v20(); virtual void v28();
    virtual void* Get30();
};

// 0x0000000140804800
bool sub_0000000140804800(sub_0000000140804800_Object* pObject)
{
    void* pFirst = pObject->Get18();
    return pFirst == pObject->Get30();
}
