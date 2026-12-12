struct D2UnknownIface
{
    virtual void V00();
    virtual void V01();
};

struct D2UnknownStrc
{
    char unk0x000[0x558];
    unsigned long long nTagged;             // 0x558
};

// 0x00000001406BD3B0
void sub_00000001406BD3B0(D2UnknownStrc* pThis)
{
    void* pObject = &pThis->nTagged;
    if (*(unsigned char*)pObject & 1)
        pObject = (void*)(*(unsigned long long*)pObject & ~1ULL);
    ((D2UnknownIface*)pObject)->V01();
}
