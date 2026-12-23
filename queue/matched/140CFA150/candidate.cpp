struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_0000000140663DD0(void* pThis);   // 0x0000000140663DD0
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_00000001406736F0(void* pThis);   // 0x00000001406736F0
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx

struct String_140CFA150
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: text is inline
    char aBuffer[16];                       // 0x18

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_140CFA150
{
    char aBase[0x570];                      // 0x000
    String_140CFA150 sFirst;                // 0x570
    String_140CFA150 sSecond;               // 0x598
    char aAt5C0[1];                         // 0x5C0
};

// Scalar deleting destructor: destroys the member at 0x5C0 and the two strings, runs the base destructor, then
// frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x0000000140CFA150
Object_140CFA150* sub_0000000140CFA150(Object_140CFA150* pThis, unsigned int nFlags)
{
    sub_0000000140663DD0(reinterpret_cast<char*>(pThis) + 0x5C0);
    pThis->sSecond.Destroy();
    pThis->sFirst.Destroy();
    sub_00000001406736F0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x648);
    }
    return pThis;
}
