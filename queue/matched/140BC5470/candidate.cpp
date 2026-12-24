// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

void* sub_0000000140084AD0(void* pString, const char* szFormat, ...);   // 0x0000000140084AD0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140C057E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    template <class... A> __forceinline void Format(const char* szFormat, A... a) { sub_0000000140084AD0(this, szFormat, a...); }
    __forceinline String_140C057E0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_140C057E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140BC5470
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140BC5470()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140BC5470()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* p) : pData(p), nSize(*(const volatile char*)p ? strlen(p) : 0) {}
};

// Who the invite came from: two names, a kind and an id.
struct Invite_140BC5470
{
    Field_140BC5470 tName;                  // 0x00
    Field_140BC5470 tTag;                   // 0x28
    int nKind;                              // 0x50
    unsigned long long nId;                 // 0x58
    unsigned long long nSecondId;           // 0x60

    __forceinline Invite_140BC5470() : nKind(3), nId(0) {}
};

struct Message_140BC5470
{
    int nKind;                              // 0x00
    Field_140BC5470 tText;                  // 0x08
};

#include <new>
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct FunctionStorage
{
    unsigned long long aStorage[8];
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_140BC5470 : FunctionImplBase
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x0000000140B96100
    void GetTypeInfo() override;   // 0x0000000140066BF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140B960F0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140B960F0
    void* GetCallable() override;   // 0x000000014005F0E0
};
struct Slot_140BC5470
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    __forceinline Slot_140BC5470() : nValue(1) { ::new ((void*)this) Impl_140BC5470(); }
    __forceinline ~Slot_140BC5470()
    {
        FunctionImplBase* pObject = (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void* sub_0000000140084AD0(void* pString, const char* szFormat, ...);   // 0x0000000140084AD0
struct Key_140B97840;
struct TextView_140B97840;
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};
struct Command_140C057E0;
bool sub_0000000140C057E0(Command_140C057E0* pCommand, String_140C057E0* pName, void* pResult, unsigned long long nIndex);   // 0x0000000140C057E0
bool sub_0000000140BC5C20(const String_140C057E0* pName, Invite_140BC5470* pInvite);   // 0x0000000140BC5C20
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Friends_140BC5470
{
    static __forceinline Friends_140BC5470* Get() { return (Friends_140BC5470*)((char*)sub_0000000140B8B7B0() + 0x508980); }
    __forceinline void Send(const Invite_140BC5470& t) { sub_0000000140BDA9C0(t, Slot_140BC5470()); }
    void sub_0000000140BDA9C0(const Invite_140BC5470& tInvite, Slot_140BC5470&& tCallback);   // 0x0000000140BDA9C0
};

__forceinline void PostString_140BC5470(const String_140C057E0& tText)
{
    if (tText.nSize > 0)
    {
        Message_140BC5470 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue(*(const Key_140B97840*)((Key_140B97840*)&tMessage), *(const TextView_140B97840*)((TextView_140B97840*)&tText));
    }
}

__forceinline void Localize(String_140C057E0& t, const StringView_1401A9400& k, const char* a) { const char* f = (const char*)sub_0000000140477D70(&k); sub_0000000140084AD0(&t, f, a); }
__forceinline void Refuse(const String_140C057E0& tName)
{
    const char* pText = tName.pData;
    String_140C057E0 tText;
    Localize(tText, "D2CommandsFriendsResponseNoPendingInviteFrom", pText);
    PostString_140BC5470(tText);
}

// The chat command that answers a friend invite: finds the pending invite from the name typed and answers it, or says
// that there is none.
// 0x0000000140BC5470
void sub_0000000140BC5470(Command_140C057E0* pCommand)
{
    String_140C057E0 tName;
    String_140C057E0 tRest;
    if (sub_0000000140C057E0(pCommand, &tName, (void*)&tRest, 0))
    {
        Invite_140BC5470 tInvite;
        if (sub_0000000140BC5C20(&tRest, &tInvite))
        {
            Friends_140BC5470::Get()->Send(tInvite);
        }
        else
        {
            Refuse(tName);
        }
    }
}
