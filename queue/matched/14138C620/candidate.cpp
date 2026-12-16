// Refreshes the object's cached string: asks its own first virtual for the string for the given key and copies it
// into the string member at +0x08.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14138C620
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14138C620()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_000000014131F7A0(String_14138C620* pThis, const String_14138C620* pOther);   // 0x000000014131F7A0

struct Object_14138C620
{
    virtual String_14138C620 GetString(void* pKey);

    String_14138C620 tString;                       // 0x08
};

// 0x000000014138C620
void sub_000000014138C620(Object_14138C620* pThis, void* pKey)
{
    sub_000000014131F7A0(&pThis->tString, &pThis->GetString(pKey));
}
