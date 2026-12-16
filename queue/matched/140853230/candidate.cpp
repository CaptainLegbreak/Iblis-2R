// Starts the result as an empty slot, then, when the source slot holds an object, reads its description, builds the
// result from it and hands what was built back to the source.
struct Description_140853230
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    bool b10;                               // 0x10
    char pad11[7];
};

struct ISource_140853230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Description_140853230 Describe();   // 0x10
    virtual void Slot3();
    virtual void Accept(void* pBuilt);      // 0x20
};

template <class T>
struct TaggedSlot_140853230
{
    unsigned long long nValue;

    // Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
    T* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (T*)(nValue & ~1ull) : (T*)this;
    }
};

struct Result_140853230
{
    unsigned long long nValue;              // 0x00
};

void* sub_0000000140853D40(unsigned long long* pResult, unsigned long long n00, unsigned long long n08, bool b10);   // 0x0000000140853D40

// 0x0000000140853230
Result_140853230* sub_0000000140853230(Result_140853230* pResult, TaggedSlot_140853230<ISource_140853230>* pSource)
{
    pResult->nValue = 1;
    ISource_140853230* pObject = pSource->Get();
    if (pObject)
    {
        Description_140853230 tDescription = pObject->Describe();
        void* pBuilt = sub_0000000140853D40(&pResult->nValue, tDescription.n00, tDescription.n08, tDescription.b10);
        pObject->Accept(pBuilt);
    }
    return pResult;
}
