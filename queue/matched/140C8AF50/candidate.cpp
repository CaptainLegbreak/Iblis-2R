struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405F4490(void* pThis);   // 0x00000001405F4490
// iblis: differs the verified tree declares four pointer parameters; this call passes only rcx
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the verified tree names this as a destructor with no parameters; this call passes the object in rcx
extern const char g_00000001416AE908[];   // 0x00000001416AE908

struct String_140C8AF50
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
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_140C8AF50
{
    const void* volatile pVtbl;             // 0x000
    char aBase[0x160];                      // 0x008
    String_140C8AF50 sFirst;                // 0x168
    char pad190[0x30];                      // 0x190
    String_140C8AF50 sSecond;               // 0x1C0
    char pad1E8[0x60];                      // 0x1E8
    char aAt248[1];                         // 0x248
};

// Scalar deleting destructor: destroys the member at 0x248 and the two strings, runs the base destructor, then
// frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x0000000140C8AF50
Object_140C8AF50* sub_0000000140C8AF50(Object_140C8AF50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416AE908;
    sub_00000001405F4490(reinterpret_cast<char*>(pThis) + 0x248);
    pThis->sSecond.Destroy();
    pThis->sFirst.Destroy();
    sub_00000001405FEA90(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x280);
    }
    return pThis;
}
