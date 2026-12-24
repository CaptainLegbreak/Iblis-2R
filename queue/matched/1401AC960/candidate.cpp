#include <new>

struct Object_1401AC960
{
    const void* pVtbl;           // 0x000
    char pad008[0x1B0];
    int n1B8;                    // 0x1B8
    bool b1BC;                   // 0x1BC
};
extern const char g_0000000141634E70[];   // 0x0000000141634E70
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_1401AC960
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_1401AC960(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_1401AC960& operator=(const OptionalInt_1401AC960& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) int(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};
extern OptionalInt_1401AC960 g_0000000141D259B8;   // 0x0000000141D259B8
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Deleting destructor: when the object holds a value and its flag is set, stores the value in the optional at 0x141D259B8;
// then runs the base destructor and frees the 0x1D0-byte object if asked.
// 0x00000001401AC960
Object_1401AC960* sub_00000001401AC960(Object_1401AC960* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141634E70;
    if (pThis->n1B8 != -1 && pThis->b1BC)
    {
        g_0000000141D259B8 = pThis->n1B8;
    }
    reinterpret_cast<Widget_1405FEA90*>(pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x1D0);
    }
    return pThis;
}
