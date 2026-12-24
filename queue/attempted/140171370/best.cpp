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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    __forceinline String_140035890(String_140035890&& t)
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
            sub_000000014005CDA0(this, t.pData, t.nSize);
    }
    __forceinline String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
__forceinline String_140035890 operator+(const char* szLeft, const String_140035890& tRight)
{
    String_140035890 t(szLeft, strlen(szLeft));
    return String_140035890(t.append(tRight.pData, tRight.nSize));
}
__forceinline String_140035890&& operator+(String_140035890&& tLeft, const char* szRight) { return static_cast<String_140035890&&>(tLeft.append(szRight, strlen(szRight))); }
__forceinline String_140035890&& operator+(String_140035890&& tLeft, const String_140035890& tRight) { return static_cast<String_140035890&&>(tLeft.append(tRight.pData, tRight.nSize)); }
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
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
NumberText sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040
// iblis: differs the same function, seen through the types this unit names
struct Array_140095460
{
    void* data;                             // 0x00
    unsigned long long count;               // 0x08
    long long capacity;                     // 0x10
};
Array_140095460* sub_0000000140095460(Array_140095460* p, const Array_140095460* q);   // 0x0000000140095460
// iblis: differs the capacity with its top bit as a sign
// The audio channels that a setting controls.
struct Channels : Array_140095460
{
    __forceinline Channels(const Channels& t) { sub_0000000140095460(this, &t); }
    __forceinline ~Channels()
    {
        if (capacity >= 0)
            sub_0000000140BB4BD0()->Free(data);
    }
};
// What a changed preset does: it sets the volume of each channel.
struct OnChange
{
    Channels tChannels;                     // 0x00

    __forceinline OnChange(const Channels& t) : tChannels(t) {}
    __forceinline OnChange(const OnChange& t) : tChannels(t.tChannels) {}
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_000000014171D708[];   // 0x000000014171D708
struct Target
{
    const void* pVtbl;                      // 0x00

    __forceinline Target() : pVtbl(g_0000000141717548) {}
};
struct OnChangeTarget : Target
{
    OnChange tCall;                         // 0x08

    __forceinline OnChangeTarget(const OnChange& t) : tCall(t) { pVtbl = g_000000014171D708; }
};
// A callable with room for a small target; the setting it is handed to destroys it.
struct Function_00000001400A4060
{
    unsigned long long aWords[5];           // 0x00

    __forceinline Function_00000001400A4060(OnChange t) { ::new (this) OnChangeTarget(t); }
    Function_00000001400A4060(const Function_00000001400A4060&);
};
struct Setting_00000001400A4060
{
    char pad00[0x30];
    int nDefault;                           // 0x30
    char pad34[0x134];

    Setting_00000001400A4060(const char* szName, const Function_00000001400A4060& tOnChange);   // 0x00000001400A3CB0
    // iblis: differs the callable by its address, which is how it is handed over; the setting destroys it
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
struct Setting_0000000140823DA0;
void sub_0000000140823DA0(Setting_0000000140823DA0* pThis, int nMin, int nMax);   // 0x0000000140823DA0
struct sub_0000000140823E40_Pipe
{
    virtual void Slot0();
    virtual void Update();
};
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it hands back the value, which its caller uses here
Setting_00000001400A4060* sub_0000000140170B20();   // 0x0000000140170B20
extern bool g_0000000141EF7037;   // 0x0000000141EF7037
__forceinline int GetInt(Setting_00000001400A4060* pSetting)
{
    sub_0000000140823E40_Pipe* const p = (sub_0000000140823E40_Pipe*)pSetting;
    p->Update();
    return sub_0000000140823E40(p);
}
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    Setting_00000001400A4060* pValue;       // 0x30
};
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Inserted
{
    void* aResult[5];                       // 0x00
};
struct Table_140170A90
{
    unsigned long long nBuckets;            // 0x00
    Node_140CA9E50** ppBuckets;             // 0x08

    Inserted sub_0000000140171750(const String_140035890& tName, Setting_00000001400A4060*& pSetting);   // 0x0000000140171750

    __forceinline Node_140CA9E50* Find(const String_140035890& tKey) const
    {
        Node_140CA9E50** const pp = ppBuckets;
        if (!pp)
            return nullptr;
        const unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        unsigned long long nIndex = nBuckets - 1;
        nIndex &= nHash;
        return *sub_0000000140069FB0(nIndex, &pp[nIndex], (const String_140CA9E50*)&tKey);
    }
};
Table_140170A90* sub_0000000140170A90();   // 0x0000000140170A90

// The volume setting of the current advanced audio preset for one kind of sound, made when it isn't there yet.
// 0x0000000140171370
Setting_00000001400A4060* sub_0000000140171370(const String_140035890& tName, const Channels& channels)
{
    OnChange tOnChange(channels);
    struct Room { unsigned long long a[5]; __forceinline Room() {} } tRoom;
    Table_140170A90* const pTable = sub_0000000140170A90();
    if (Node_140CA9E50* const pNode = pTable->Find(tName))
        return pNode->pValue;
    const int nPreset = g_0000000141EF7037 ? GetInt(sub_0000000140170B20()) : 0;
    String_140035890 tKey = "Audio " + tName + " Preset " + reinterpret_cast<const String_140035890&>(static_cast<const NumberText&>(sub_0000000140BC5040(nPreset)));
    void* const pMemory = GetAllocator()->Allocate(sizeof(Setting_00000001400A4060), 16);
    Setting_00000001400A4060* pSetting;
    if (pMemory)
    {
        ::new (&tRoom) Function_00000001400A4060(tOnChange);
        pSetting = ::new (pMemory) Setting_00000001400A4060(tKey.pData, (Function_00000001400A4060&)tRoom);
    }
    else
        pSetting = nullptr;
    Setting_00000001400A4060* const pNew = pSetting;
    sub_0000000140823DA0((Setting_0000000140823DA0*)pNew, 0, 100);
    pNew->nDefault = 100;
    pTable->sub_0000000140171750(tName, pSetting);
    return pSetting;
}
