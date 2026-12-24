struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Base_1405FEA90
{
    char unk0x00[0x168];
    // 0x00000001405FEA90
    ~Base_1405FEA90();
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

struct Object_140611FF0 : Base_1405FEA90
{
    char unk0x168[0x10];
    char* pData;                            // 0x178
    unsigned long long nSize;               // 0x180
    long long nCapacity;                    // 0x188, negative while the inline buffer is used

    ~Object_140611FF0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

// Deleting destructor: frees the string's heap buffer, runs the base destructor, then frees the object if asked.
// 0x0000000140611FF0
Object_140611FF0* sub_0000000140611FF0(Object_140611FF0* pThis, unsigned int nFlags)
{
    pThis->~Object_140611FF0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x190);
    }
    return pThis;
}
