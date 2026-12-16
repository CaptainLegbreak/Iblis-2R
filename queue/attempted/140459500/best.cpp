// iblis: std:c++17

struct Object_140459500
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Vector_140459500
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aInline[0x100];                // 0x18

    ~Vector_140459500()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Func_140459500
{
    Tagged14005F1C0 tSlot;              // 0x00
    char pad08[0x20];                   // 0x08

    ~Func_140459500()
    {
        Object_140459500* pObject = (tSlot.nValue & 1)
            ? (Object_140459500*)(tSlot.nValue & ~1ull)
            : (Object_140459500*)&tSlot;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
};

struct Local_140459500
{
    char pad00[0x40];
    Vector_140459500 tVec;              // 0x40
    Func_140459500 tFunc;               // 0x158

    Local_140459500(void* pArg);   // 0x00000001403991D0
};

struct Owner_140459500
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

void sub_00000001403AD3B0(void* p0, void* p8, void* pArg2, const Local_140459500& rLocal);   // 0x00000001403AD3B0

// 0x0000000140459500
int sub_0000000140459500(Owner_140459500* pThis, void* pArg2)
{
    if (!pArg2)
        return 0;

    Local_140459500 tLocal(pThis->p18);
    sub_00000001403AD3B0(pThis->p0, pThis->p8, pArg2, tLocal);
    return 1;
}
