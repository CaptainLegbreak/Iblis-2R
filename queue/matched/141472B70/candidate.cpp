// Sends the object's name to its listener once: builds a copy of the name at +0x38 and passes it to the listener's
// fifth method, then marks the object as sent.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_140079DF0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: storage not owned
    char aBuffer[16];
    String_140079DF0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_140079DF0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_0000000140079DF0(String_140079DF0* self,String_140079DF0* other);   // 0x0000000140079DF0
int sub_000000014144F570();   // 0x000000014144F570
struct IListener_141472B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnName(String_140079DF0* pName);
};
struct Object_141472B70
{
    char aUnk00[0x8];
    IListener_141472B70 tListener;          // 0x08
    char aUnk10[0x28];
    String_140079DF0 tName;                // 0x38
    char aUnk60[0x38];
    bool bSent;                             // 0x98
};
// 0x0000000141472B70
void sub_0000000141472B70(Object_141472B70* pThis)
{
    if (pThis->bSent)
        return;
    if (sub_000000014144F570())
        sub_000000014144F570();
    String_140079DF0 tName;
    sub_0000000140079DF0(&tName, &pThis->tName);
    pThis->tListener.OnName(&tName);
    pThis->bSent = true;
}
