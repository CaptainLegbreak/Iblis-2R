class sub_0000000140C78F70_Handler
{
public:
    virtual void vfunc0();
    virtual void Invoke(void*& pFirst, void*& pSecond);   // +0x08
};

struct sub_0000000140C78F70_Slot
{
    union
    {
        unsigned long long nValue;
        unsigned char nTag;
    };

    bool IsIndirect() const { return (nTag & 1) != 0; }
    sub_0000000140C78F70_Handler* Get()
    {
        if (IsIndirect())
            return reinterpret_cast<sub_0000000140C78F70_Handler*>(nValue & ~1ull);
        return reinterpret_cast<sub_0000000140C78F70_Handler*>(this);
    }
};

struct sub_0000000140C78F70_Object
{
    char aUnk00[0x60];
    sub_0000000140C78F70_Slot tSlot;   // 0x60
};

// 0x0000000140C78F70
void sub_0000000140C78F70(sub_0000000140C78F70_Object* pObject, void* pFirst, void* pSecond)
{
    if (pObject->tSlot.Get())
    {
        void* pB = pSecond;
        void* pA = pFirst;
        pObject->tSlot.Get()->Invoke(pA, pB);
    }
}
