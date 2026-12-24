// iblis: std:c++17
#include <cstring>
#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline String_1400357E0(String_1400357E0&& t)
    {
        if (!t.bNotOwned)
        {
            pData = t.pData;
            nSize = t.nSize;
            nCapacity = t.nCapacity;
            bNotOwned = 0;
            t.nSize = 0;
            t.pData = t.aBuffer;
            t.nCapacity = 0xF;
            t.bNotOwned = 1;
            t.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, t.pData, t.nSize);
    }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
__forceinline String_1400357E0 operator+(const char* szLeft, const String_1400357E0& tRight)
{
    String_1400357E0 t(szLeft, strlen(szLeft));
    return String_1400357E0(t.append(tRight.pData, tRight.nSize));
}
__forceinline String_1400357E0&& operator+(String_1400357E0&& tLeft, const char* szRight) { return static_cast<String_1400357E0&&>(tLeft.append(szRight, strlen(szRight))); }
__forceinline String_1400357E0&& operator+(String_1400357E0&& tLeft, const String_1400357E0& tRight) { return static_cast<String_1400357E0&&>(tLeft.append(tRight.pData, tRight.nSize)); }
// The number as a string, by value.
struct NumberText
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    NumberText(const NumberText&);
    __forceinline ~NumberText()
    {
        if (!bNotOwned)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
NumberText sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00
// iblis: differs the same function, seen through the types this unit names
struct Array_140084A20
{
    void* data;                             // 0x00
    unsigned long long count;               // 0x08
    long long capacity;                     // 0x10
};
Array_140084A20* sub_0000000140084A20(Array_140084A20* p, const Array_140084A20* q);   // 0x0000000140084A20
// iblis: differs the capacity with its top bit as a sign
// The audio channels that a setting controls.
struct Channels : Array_140084A20
{
    __forceinline Channels(const Channels& t) { sub_0000000140084A20(this, &t); }
    __forceinline ~Channels()
    {
        if (capacity >= 0)
            sub_0000000140B3AC60()->Free(data);
    }
};
// What a changed preset does: it sets the volume of each channel.
struct OnChange
{
    Channels tChannels;                     // 0x00

    __forceinline OnChange(const Channels& t) : tChannels(t) {}
    __forceinline OnChange(const OnChange& t) : tChannels(t.tChannels) {}
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_0000000141631948[];   // 0x0000000141631948
struct Target
{
    const void* pVtbl;                      // 0x00

    __forceinline Target() : pVtbl(g_000000014162B7F8) {}
};
struct OnChangeTarget : Target
{
    OnChange tCall;                         // 0x08

    __forceinline OnChangeTarget(const OnChange& t) : tCall(t) { pVtbl = g_0000000141631948; }
};
// A callable with room for a small target; the setting it is handed to destroys it.
struct Function_0000000140093760
{
    unsigned long long aWords[5];           // 0x00

    __forceinline Function_0000000140093760(OnChange t) { ::new (this) OnChangeTarget(t); }
    Function_0000000140093760(const Function_0000000140093760&);
};
struct Setting_0000000140093760
{
    char pad00[0x30];
    int nDefault;                           // 0x30
    char pad34[0x134];

    Setting_0000000140093760(const char* szName, const Function_0000000140093760& tOnChange);   // 0x00000001400933B0
    // iblis: differs the callable by its address, which is how it is handed over; the setting destroys it
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Setting_00000001407B2C80;
void sub_00000001407B2C80(Setting_00000001407B2C80* pThis, int nMin, int nMax);   // 0x00000001407B2C80
struct sub_00000001407B2D20_Pipe
{
    virtual void Slot0();
    virtual void Update();
};
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs it hands back the value, which its caller uses here
Setting_0000000140093760* sub_0000000140142380();   // 0x0000000140142380
extern bool g_0000000141E07BCF;   // 0x0000000141E07BCF
__forceinline int GetInt(Setting_0000000140093760* pSetting)
{
    sub_00000001407B2D20_Pipe* const p = (sub_00000001407B2D20_Pipe*)pSetting;
    p->Update();
    return sub_00000001407B2D20(p);
}
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    Setting_0000000140093760* pValue;       // 0x30
};
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Inserted
{
    void* aResult[5];                       // 0x00
};
struct Table_1401422F0
{
    unsigned long long nBuckets;            // 0x00
    Node_140C2E2D0** ppBuckets;             // 0x08

    Inserted sub_0000000140142FB0(const String_1400357E0& tName, Setting_0000000140093760*& pSetting);   // 0x0000000140142FB0

    __forceinline Node_140C2E2D0* Find(const String_1400357E0& tKey) const
    {
        Node_140C2E2D0** const pp = ppBuckets;
        if (!pp)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        unsigned long long nIndex = nBuckets - 1;
        nIndex &= nHash;
        return *sub_0000000140064A60(nIndex, &pp[nIndex], (const String_140C2E2D0*)&tKey);
    }
};
Table_1401422F0* sub_00000001401422F0();   // 0x00000001401422F0

// The volume setting of the current advanced audio preset for one kind of sound, made when it isn't there yet.
// 0x0000000140142BD0
Setting_0000000140093760* sub_0000000140142BD0(const String_1400357E0& tName, const Channels& channels)
{
    OnChange tOnChange(channels);
    struct Room { unsigned long long a[5]; __forceinline Room() {} } tRoom;
    Table_1401422F0* const pTable = sub_00000001401422F0();
    if (Node_140C2E2D0* const pNode = pTable->Find(tName))
        return pNode->pValue;
    const int nPreset = g_0000000141E07BCF ? GetInt(sub_0000000140142380()) : 0;
    String_1400357E0 tKey = "Audio " + tName + " Preset " + reinterpret_cast<const String_1400357E0&>(static_cast<const NumberText&>(sub_0000000140B4AD00(nPreset)));
    void* const pMemory = GetAllocator()->Allocate(sizeof(Setting_0000000140093760), 16);
    Setting_0000000140093760* pSetting;
    if (pMemory)
    {
        ::new (&tRoom) Function_0000000140093760(tOnChange);
        pSetting = ::new (pMemory) Setting_0000000140093760(tKey.pData, (Function_0000000140093760&)tRoom);
    }
    else
        pSetting = nullptr;
    Setting_0000000140093760* const pNew = pSetting;
    sub_00000001407B2C80((Setting_00000001407B2C80*)pNew, 0, 100);
    pNew->nDefault = 100;
    pTable->sub_0000000140142FB0(tName, pSetting);
    return pSetting;
}
