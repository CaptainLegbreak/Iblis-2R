// 0x0000000141295210  calls a stored callable's second slot with a true flag

struct sub_0000000141295210_Tag
{
    bool bValue;    // 0x00
    int nUnused;    // 0x04
};

struct sub_0000000141295210_Impl
{
    virtual void Slot0();
    virtual void Invoke(sub_0000000141295210_Tag* pTag);
};

struct sub_0000000141295210_Function
{
    unsigned long long nTaggedPointer;     // bit 0: the implementation is on the heap

    sub_0000000141295210_Impl* GetObject()
    {
        if (*reinterpret_cast<const unsigned char*>(this) & 1)
            return reinterpret_cast<sub_0000000141295210_Impl*>(nTaggedPointer & ~1ull);
        return reinterpret_cast<sub_0000000141295210_Impl*>(this);
    }
};

// 0x0000000141295210
void sub_0000000141295210(sub_0000000141295210_Tag tTag, sub_0000000141295210_Function* pFunction)
{
    tTag.bValue = true;
    pFunction->GetObject()->Invoke(&tTag);
}
