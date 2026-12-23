// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

void* sub_000000014005EDE0(void* pString, const char* szFormat, ...);   // 0x000000014005EDE0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140C408A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    template <class... A> __forceinline void Format(const char* szFormat, A... a) { sub_000000014005EDE0(this, szFormat, a...); }
    __forceinline String_140C408A0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_140C408A0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140C40B30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140C40B30()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140C40B30()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0(const char* p) : pData(p), nSize(*(const volatile char*)p ? strlen(p) : 0) {}
};

// Who the invite came from: two names, a kind and an id.
struct Invite_140C408A0
{
    Field_140C40B30 tName;                  // 0x00
    Field_140C40B30 tTag;                   // 0x28
    int nKind;                              // 0x50
    unsigned long long nId;                 // 0x58
    unsigned long long nSecondId;           // 0x60

    __forceinline Invite_140C408A0() : nKind(3), nId(0) {}
};

struct Message_140C40B30
{
    int nKind;                              // 0x00
    Field_140C40B30 tText;                  // 0x08
};

#include <new>
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct FunctionStorage
{
    unsigned long long aStorage[8];
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_140C40B30 : FunctionImplBase
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x0000000140C10D90
    void GetTypeInfo() override;   // 0x000000014006C580
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C10D80
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C10D80
    void* GetCallable() override;   // 0x000000014005F300
};
struct Slot_140C40B30
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    __forceinline Slot_140C40B30() : nValue(1) { ::new ((void*)this) Impl_140C40B30(); }
    __forceinline ~Slot_140C40B30()
    {
        FunctionImplBase* pObject = (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void* sub_000000014005EDE0(void* pString, const char* szFormat, ...);   // 0x000000014005EDE0
struct Key_140C12500;
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};
struct Command_140C81110;
bool sub_0000000140C81110(Command_140C81110* pCommand, String_140C408A0* pName, void* pResult, unsigned long long nIndex);   // 0x0000000140C81110
bool sub_0000000140C41050(const String_140C408A0* pName, Invite_140C408A0* pInvite);   // 0x0000000140C41050
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Friends_140C40B30
{
    static __forceinline Friends_140C40B30* Get() { return (Friends_140C40B30*)((char*)sub_0000000140C062C0() + 0x5089B0); }
    __forceinline void Send(const Invite_140C408A0& t) { sub_0000000140C56050(t, Slot_140C40B30()); }
    void sub_0000000140C56050(const Invite_140C408A0& tInvite, Slot_140C40B30&& tCallback);   // 0x0000000140C56050
};

__forceinline void PostString_140C40B30(const String_140C408A0& tText)
{
    if (tText.nSize > 0)
    {
        Message_140C40B30 tMessage;
        tMessage.nKind = 10;
        ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue(*(const Key_140C12500*)((Key_140C12500*)&tMessage), *(const TextView_140C12500*)((TextView_140C12500*)&tText));
    }
}

__forceinline void Localize(String_140C408A0& t, const StringView_1401EB9D0& k, const char* a) { const char* f = (const char*)sub_00000001404C3C50(&k); sub_000000014005EDE0(&t, f, a); }
__forceinline void Refuse(const String_140C408A0& tName)
{
    const char* pText = tName.pData;
    String_140C408A0 tText;
    Localize(tText, "D2CommandsFriendsResponseNoPendingInviteFrom", pText);
    PostString_140C40B30(tText);
}

// The chat command that answers a friend invite: finds the pending invite from the name typed and answers it, or says
// that there is none.
// 0x0000000140C40B30
void sub_0000000140C40B30(Command_140C81110* pCommand)
{
    String_140C408A0 tName;
    String_140C408A0 tRest;
    if (sub_0000000140C81110(pCommand, &tName, (void*)&tRest, 0))
    {
        Invite_140C408A0 tInvite;
        if (sub_0000000140C41050(&tRest, &tInvite))
        {
            Friends_140C40B30::Get()->Send(tInvite);
        }
        else
        {
            Refuse(tName);
        }
    }
}
