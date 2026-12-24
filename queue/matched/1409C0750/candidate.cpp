struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_0000000141679E10[];   // 0x0000000141679E10
extern const char g_000000014167AEB0[];   // 0x000000014167AEB0

struct Object_1409C4E20;
void sub_00000001409C2EB0(Object_1409C4E20* pObject);   // 0x00000001409C2EB0

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs the last two arguments are never read by the callee, and this caller leaves them unset

// A key registered in an index; leaving takes it out again.
struct IndexedKey_1409C0750
{
    void* pKey;                             // 0x00
    char unk0x08[0x18 - 0x08];
    char* pIndex;                           // 0x18
    char unk0x20[0x30 - 0x20];

    ~IndexedKey_1409C0750() { sub_00000001409A4740(pIndex, pKey); }
};

// An owned buffer: the capacity is negative when the storage is not owned.
struct Buffer_1409C0750
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_1409C0750()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_1409C0750
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    const void* pSecondVtbl;                // 0x20
    char unk0x28[0xA0 - 0x28];
    IndexedKey_1409C0750 tFirstKey;         // 0xA0
    IndexedKey_1409C0750 tSecondKey;        // 0xD0
    char unk0x100[0x138 - 0x100];
    Buffer_1409C0750 tFirstBuffer;          // 0x138
    char unk0x150[0x1B0 - 0x150];
    Buffer_1409C0750 tSecondBuffer;         // 0x1B0
};

struct Object_1409C5D00;
void sub_00000001409C5D00(Object_1409C5D00* pThis);   // 0x00000001409C5D00

// Destructor: runs the teardown, frees both owned buffers, takes both keys out of their indexes, then runs the base
// destructor.
// 0x00000001409C0750
void sub_00000001409C0750(Object_1409C5D00* pNode)
{
    Object_1409C0750* pObject = reinterpret_cast<Object_1409C0750*>(pNode);
    pObject->pVtbl = g_0000000141679E10;
    pObject->pSecondVtbl = g_000000014167AEB0;
    sub_00000001409C5D00(pNode);
    pObject->tSecondBuffer.~Buffer_1409C0750();
    pObject->tFirstBuffer.~Buffer_1409C0750();
    pObject->tSecondKey.~IndexedKey_1409C0750();
    pObject->tFirstKey.~IndexedKey_1409C0750();
    sub_00000001409C2EB0(reinterpret_cast<Object_1409C4E20*>(pObject));
}
