struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_000000014178E200[];   // 0x000000014178E200
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140746DE0
{
    ~Array_140746DE0();   // 0x0000000140746DE0
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct String_1413C1E80
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413C1E80()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Member38_1413C1E80
{
    char aData[0x18];
    ~Member38_1413C1E80() { ((Array_140746DE0*)this)->~Array_140746DE0(); }
};

struct Member50_1413C1E80
{
    char aData[0x18];
    ~Member50_1413C1E80() { sub_0000000140724520((Array_140724520*)this); }
};

struct Base_1413C1E80
{
    const void* pVtbl;
    ~Base_1413C1E80() { pVtbl = g_000000014176C5F0; }
};

struct Object_1413C1E80 : Base_1413C1E80
{
    String_1413C1E80 tName;            // 0x08
    char aUnk20[0x18];          // 0x20
    Member38_1413C1E80 tFirst;         // 0x38
    Member50_1413C1E80 tSecond;        // 0x50
    ~Object_1413C1E80() { pVtbl = g_000000014178E200; }
};

// Destructor body: destroys the two members, frees the name string's heap storage, then resets the vtable to the base's.
// 0x00000001413C1E80
void sub_00000001413C1E80(Object_1413C1E80* pObject)
{
    pObject->~Object_1413C1E80();
}
