class sub_0000000140BFD9E0_Handler
{
public:
    virtual void vfunc0();
    virtual void Invoke(void*& pFirst, void*& pSecond);   // +0x08
};

struct sub_0000000140BFD9E0_Slot
{
    union
    {
        unsigned long long nValue;
        unsigned char nTag;
    };

    bool IsIndirect() const { return (nTag & 1) != 0; }
    sub_0000000140BFD9E0_Handler* Get()
    {
        if (IsIndirect())
            return reinterpret_cast<sub_0000000140BFD9E0_Handler*>(nValue & ~1ull);
        return reinterpret_cast<sub_0000000140BFD9E0_Handler*>(this);
    }
};

struct sub_0000000140BFD9E0_Object
{
    char aUnk00[0x60];
    sub_0000000140BFD9E0_Slot tSlot;   // 0x60
};

// 0x0000000140BFD9E0
void sub_0000000140BFD9E0(sub_0000000140BFD9E0_Object* pObject, void* pFirst, void* pSecond)
{
    if (pObject->tSlot.Get())
    {
        void* pB = pSecond;
        void* pA = pFirst;
        pObject->tSlot.Get()->Invoke(pA, pB);
    }
}
