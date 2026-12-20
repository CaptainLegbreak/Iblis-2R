struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141766DE0[];   // 0x0000000141766DE0
extern const char g_00000001417680D0[];   // 0x00000001417680D0

struct Object_140A35BA0;
void sub_0000000140A35BA0(Object_140A35BA0* pObject);   // 0x0000000140A35BA0

void sub_0000000140A17350(char* pIndex, void* pKey);   // 0x0000000140A17350
// iblis: differs the last two arguments are never read by the callee, and this caller leaves them unset

// A key registered in an index; leaving takes it out again.
struct IndexedKey_140A333B0
{
    void* pKey;                             // 0x00
    char unk0x08[0x18 - 0x08];
    char* pIndex;                           // 0x18
    char unk0x20[0x30 - 0x20];

    ~IndexedKey_140A333B0() { sub_0000000140A17350(pIndex, pKey); }
};

// An owned buffer: the capacity is negative when the storage is not owned.
struct Buffer_140A333B0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_140A333B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_140A333B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    const void* pSecondVtbl;                // 0x20
    char unk0x28[0xA0 - 0x28];
    IndexedKey_140A333B0 tFirstKey;         // 0xA0
    IndexedKey_140A333B0 tSecondKey;        // 0xD0
    char unk0x100[0x138 - 0x100];
    Buffer_140A333B0 tFirstBuffer;          // 0x138
    char unk0x150[0x1B0 - 0x150];
    Buffer_140A333B0 tSecondBuffer;         // 0x1B0
};

struct sub_0000000140A29E80_Node;
void sub_0000000140A389F0(sub_0000000140A29E80_Node* pNode);   // 0x0000000140A389F0

// Destructor: runs the teardown, frees both owned buffers, takes both keys out of their indexes, then runs the base
// destructor.
// 0x0000000140A333B0
void sub_0000000140A333B0(sub_0000000140A29E80_Node* pNode)
{
    Object_140A333B0* pObject = reinterpret_cast<Object_140A333B0*>(pNode);
    pObject->pVtbl = g_0000000141766DE0;
    pObject->pSecondVtbl = g_00000001417680D0;
    sub_0000000140A389F0(pNode);
    pObject->tSecondBuffer.~Buffer_140A333B0();
    pObject->tFirstBuffer.~Buffer_140A333B0();
    pObject->tSecondKey.~IndexedKey_140A333B0();
    pObject->tFirstKey.~IndexedKey_140A333B0();
    sub_0000000140A35BA0(reinterpret_cast<Object_140A35BA0*>(pObject));
}
