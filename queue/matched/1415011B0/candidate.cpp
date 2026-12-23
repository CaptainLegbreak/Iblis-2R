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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140088C40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: storage not owned
    char aBuffer[16];
    String_140088C40() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_140088C40()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_0000000140088C40(String_140088C40* self,String_140088C40* other);   // 0x0000000140088C40
int sub_00000001414DDBA0();   // 0x00000001414DDBA0
struct IListener_1415011B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnName(String_140088C40* pName);
};
struct Object_1415011B0
{
    char aUnk00[0x8];
    IListener_1415011B0 tListener;          // 0x08
    char aUnk10[0x28];
    String_140088C40 tName;                // 0x38
    char aUnk60[0x38];
    bool bSent;                             // 0x98
};
// 0x00000001415011B0
void sub_00000001415011B0(Object_1415011B0* pThis)
{
    if (pThis->bSent)
        return;
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    String_140088C40 tName;
    sub_0000000140088C40(&tName, &pThis->tName);
    pThis->tListener.OnName(&tName);
    pThis->bSent = true;
}
