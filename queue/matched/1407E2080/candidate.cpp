// Starts the result as an empty slot, then, when the source slot holds an object, reads its description, builds the
// result from it and hands what was built back to the source.
struct Description_1407E2080
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    bool b10;                               // 0x10
    char pad11[7];
};

struct ISource_1407E2080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Description_1407E2080 Describe();   // 0x10
    virtual void Slot3();
    virtual void Accept(void* pBuilt);      // 0x20
};

template <class T>
struct TaggedSlot_1407E2080
{
    unsigned long long nValue;

    // Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
    T* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (T*)(nValue & ~1ull) : (T*)this;
    }
};

struct Result_1407E2080
{
    unsigned long long nValue;              // 0x00
};

void* sub_00000001407E2B90(unsigned long long* pResult, unsigned long long n00, unsigned long long n08, bool b10);   // 0x00000001407E2B90

// 0x00000001407E2080
Result_1407E2080* sub_00000001407E2080(Result_1407E2080* pResult, TaggedSlot_1407E2080<ISource_1407E2080>* pSource)
{
    pResult->nValue = 1;
    ISource_1407E2080* pObject = pSource->Get();
    if (pObject)
    {
        Description_1407E2080 tDescription = pObject->Describe();
        void* pBuilt = sub_00000001407E2B90(&pResult->nValue, tDescription.n00, tDescription.n08, tDescription.b10);
        pObject->Accept(pBuilt);
    }
    return pResult;
}
