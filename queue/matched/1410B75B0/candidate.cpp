struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with an inline buffer; the top bit of the capacity marks storage it does not own.
struct String_1410B75B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char szBuffer[16];                      // 0x18

    String_1410B75B0()
    {
        pData = szBuffer;
        nCapacity = (long long)0x800000000000000fULL;
        nSize = 0;
        szBuffer[0] = 0;
    }
    ~String_1410B75B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Event_1410B75B0
{
    int nId;                                // 0x00
    String_1410B75B0 tText;                 // 0x08

    explicit Event_1410B75B0(int nIdIn) : nId(nIdIn) {}
};

struct IListener_1410B75B0
{
    virtual void Slot0();
    virtual void Notify(Event_1410B75B0* pEvent);
};

// Holds either a listener inline or, with bit 0 set, a tagged pointer to one.
struct ListenerRef_1410B75B0
{
    unsigned long long nTagged;             // 0x00

    IListener_1410B75B0* Get()
    {
        if (*(const unsigned char*)this & 1)
            return (IListener_1410B75B0*)(nTagged & ~1ull);
        return (IListener_1410B75B0*)this;
    }
};

// Sends an event carrying the id and an empty string to the listener.
// 0x00000001410B75B0
void sub_00000001410B75B0(void* pThis, const int* pId, ListenerRef_1410B75B0* pRef)
{
    Event_1410B75B0 tEvent(*pId);
    pRef->Get()->Notify(&tEvent);
}
