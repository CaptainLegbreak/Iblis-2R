struct sub_0000000140A34A40_Object
{
    virtual void Virtual0(int nValue);
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140A34A40
void sub_0000000140A34A40(sub_0000000140A34A40_Object* pObject, void* pTarget)
{
    pObject->Virtual0(0);
    sub_0000000140A3BEB0(pTarget, 0, 0x80000000);
}
