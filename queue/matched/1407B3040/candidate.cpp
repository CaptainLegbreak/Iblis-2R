struct Function_1407B3040
{
    virtual void Slot0();
    virtual int Call(int* pValue);          // 0x08
};

// Holds a callable either inline or, with bit 0 of the first word set, as a pointer to one kept elsewhere.
struct Holder_1407B3040
{
    union
    {
        unsigned long long nWord;           // 0x00
        unsigned char nTag;                 // 0x00, bit 0
    };
    char aStorage[0x20];                    // 0x08, 0x28 bytes in all
};

inline Function_1407B3040* GetFunction_1407B3040(Holder_1407B3040* pHolder)
{
    if (pHolder->nTag & 1)
        pHolder = reinterpret_cast<Holder_1407B3040*>(pHolder->nWord & ~static_cast<unsigned long long>(1));
    return reinterpret_cast<Function_1407B3040*>(pHolder);
}

struct Object_1407B3040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10

    char aUnk08[0x0C - 0x08];
    int nValue;                             // 0x0C
    char aUnk10[0xC8 - 0x10];
    Holder_1407B3040 tSecond;               // 0xC8
    Holder_1407B3040 tFirst;                // 0xF0
};

__declspec(noalias) void sub_00000001407B30C0(Object_1407B3040* pObject);   // 0x00000001407B30C0
// iblis: differs takes the object whose two callables it runs; the other unit names that object Object_0A79E0

// Passes nInput through the first callable and its result through the second, stores the result, updates the
// object and finishes with sub_00000001407B30C0.
// 0x00000001407B3040
void sub_00000001407B3040(void* pObjectArg, int nInput)
{
    Object_1407B3040* pObject = (Object_1407B3040*)pObjectArg;
 int c_nInput = nInput; int& l_nInput = c_nInput;
    Holder_1407B3040* pSecond = &pObject->tSecond;
    int nFirst = GetFunction_1407B3040(&pObject->tFirst)->Call(&l_nInput);
    pObject->nValue = GetFunction_1407B3040(pSecond)->Call(&nFirst);
    pObject->Update();
    sub_00000001407B30C0(pObject);
}
