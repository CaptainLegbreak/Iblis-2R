// Constructor of a debug-panel entry {bool, name (blz string, +0x08), callback (+0x30), int (+0x58)} from a name
// and a callback taken by value (destroyed here, as the x64 callee does): the name is copied (0x140076190), the
// callback moved (0x14017D8D0 after the tag is set to 1). Callback storage as in the verified 0x1404649F0.

typedef unsigned long long Size;

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct BlzString
{
    char* szData;                                     // +0x00
    Size nLength;                                    // +0x08
    long long nCapacity;                             // +0x10
    char aBuffer[0x10];                              // +0x18

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments

    BlzString(const BlzString& tOther)
    {
        Assign(tOther.szData, tOther.nLength);
    }

    ~BlzString()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = szData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned long long nTaggedObject;
    unsigned char aInlineData[0x20];

    __forceinline DamageCallbackObject* GetObject()
    {
        // the tag test reads the low byte (the original tests the member with a byte compare)
        if (static_cast<unsigned char>(nTaggedObject) & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();   // 0x000000014007F5F0
    void MoveFrom(DamageCallbackStorage* pOther);   // 0x000000014017D8D0

    DamageCallbackStorage(DamageCallbackStorage&& tOther) : nTaggedObject(1)
    {
        MoveFrom(&tOther);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct sub_00000001401D04E0_Entry
{
    bool bFlag;                                        // +0x00
    BlzString tName;                                   // +0x08
    DamageCallbackStorage tCallback;                   // +0x30
    int nValue;                                        // +0x58

    sub_00000001401D04E0_Entry(BlzString tNameArg, DamageCallbackStorage tCallbackArg);
};

// 0x00000001401D04E0
sub_00000001401D04E0_Entry::sub_00000001401D04E0_Entry(BlzString tNameArg, DamageCallbackStorage tCallbackArg)
    : bFlag(false), tName(tNameArg), tCallback(static_cast<DamageCallbackStorage&&>(tCallbackArg)), nValue(0)
{
}
