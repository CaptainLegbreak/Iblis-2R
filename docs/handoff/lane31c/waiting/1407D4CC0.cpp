// iblis: std:c++17
#include <string.h>
#include <atomic>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_14007A040
{
    void* a00[11];                          // 0x00

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A string with a 16-character buffer of its own; the capacity's top bit is set while the text is in that buffer.
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    void* aBuffer[2];                       // 0x18, characters

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// The same with a buffer of 0x9A characters.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_140064800()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000009Aull;
    }
    String_140064800(const char* pText);   // 0x0000000140064800
    __forceinline ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The constructor at 0x140064800 again, for the one string the original builds in place.
struct Text_1407D4CC0 : String_140064800
{
    __forceinline Text_1407D4CC0(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
        unsigned long long nLength;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x800000000000009Aull;
            ((String_1400357E0*)this)->reserve(nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nCapacity = 0x800000000000009Aull;
            nLength = 0;
            ((String_1400357E0*)this)->reserve(0);
        }
        char* pEnd = pData + nLength;
        *pEnd = 0;
        nSize = nLength;
    }
};

// RapidJSON (MIT): values, members and the iterator over them.
struct JsonValue
{
    union
    {
        struct
        {
            unsigned int nCount;            // 0x00
            unsigned int nCapacity;         // 0x04
            unsigned long long nPointer;    // 0x08, the low 48 bits
        };
        struct
        {
            char aInline[0x0E];             // 0x00
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsObject() const { return nFlags == 3; }
    bool IsArray() const { return nFlags == 4; }
    bool IsString() const { return ((nFlags >> 10) & 1) != 0; }
    const char* GetString() const { return (nFlags & 0x1000) ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
    JsonValue* Begin() const { return (JsonValue*)(nPointer & 0xFFFFFFFFFFFFull); }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject;
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420
// iblis: differs the iterator is a class returned in memory; written with its address because the original leaves it there
struct JsonIterator
{
    JsonMember* ptr;                        // 0x00

    __forceinline JsonIterator() {}
    __forceinline JsonIterator(JsonMember* pMember) : ptr(pMember) {}
    __forceinline JsonIterator(const JsonIterator& tOther) : ptr(tOther.ptr) {}
    __forceinline JsonMember* Base() const { return ptr; }
    __forceinline JsonMember* operator->() const { return ptr; }
    __forceinline bool operator==(JsonIterator tOther) const { return ptr == tOther.ptr; }
    __forceinline bool operator!=(JsonIterator tOther) const { return Base() != tOther.Base(); }
};
__forceinline JsonMember* Members(const JsonValue* pObject)
{
    return (JsonMember*)(pObject->nPointer & 0xFFFFFFFFFFFFull);
}
__forceinline JsonIterator MemberEnd(const JsonValue* pObject)
{
    return JsonIterator(Members(pObject) + pObject->nCount);
}
__forceinline JsonMember* FindIn(const JsonValue* pObject, const char* szName)
{
    JsonIterator it;
    FindMember((JsonObject*)pObject, &it.ptr, szName);
    return it.ptr;
}
struct JsonRef_1407D4CC0
{
    JsonValue* pValue;                      // 0x00
};

__forceinline String_000000014005D040 Move(String_140064800&& tText)
{
    return String_000000014005D040(reinterpret_cast<String_000000014005D040&&>(tText));
}
__forceinline String_000000014005D040 GetText(const JsonValue* pValue)
{
    return Move(String_140064800(pValue->GetString()));
}
__forceinline void Assign(String_140064800* pOut, String_000000014005D040&& tText)
{
    reinterpret_cast<String_14007A040*>(pOut)->MoveFrom(reinterpret_cast<String_14007A040&>(tText));
}
// Reads a text member; without one the text is empty and the answer is false.
__forceinline bool ReadText(const JsonValue* pObject, const char* szName, String_140064800* pOut)
{
    JsonIterator it;
    FindMember((JsonObject*)pObject, &it.ptr, szName);
    if (it == MemberEnd(pObject) || !it->value.IsString())
    {
        reinterpret_cast<String_1400357E0*>(pOut)->assign(nullptr, 0);
        return false;
    }
    Assign(pOut, GetText(&it->value));
    return true;
}

// Compares two strings without regard to the case of A to Z.
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}
// 0x0000000140B4BC10
static __declspec(noinline) int sub_0000000140B4BC10(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}
__forceinline bool IsSame(const char* pFirst, const char* pSecond)
{
    return !sub_0000000140B4BC10(pFirst, pSecond);
}

struct Resource_14051CD50
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    // An atomic load between the compiler barriers of its header, copied from the recorded 0x14051CD50. The original reads the byte at
    // 0x1407D4F5B here; that it is shared between threads shows in 0x1407CE7A7, which writes it (+0xC8) with a locked instruction.
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void Release(Resource_14051CD50* pShared);   // 0x00000001408AAD30
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Resource_14051CD50* pShared;            // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    ~RefPtr()
    {
        if (pShared)
            Release(pShared);
    }
};
struct Lookup_14051CD50
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
// The argument copy of a reference; the callee releases it.
struct Texture_1408E14C0
{
    Resource_14051CD50* p;                  // 0x00

    Texture_1408E14C0(const RefPtr& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1408E14C0
{
    void* p;                                // 0x00
};
void sub_00000001408E14C0(Texture_1408E14C0* pTexture, Owner_1408E14C0* pOwner);   // 0x00000001408E14C0
// iblis: differs both classes go by address; written out because the original builds them in slots of their own

struct Table_14051CD50
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_14051CD50 sub_000000014053E790(void* pArg1);   // 0x000000014053E790
    __forceinline RefPtr Load(void* pArg1);
};
RefPtr Table_14051CD50::Load(void* pArg1)
{
    const Lookup_14051CD50 tFound = sub_000000014053E790(pArg1);
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        Owner_1408E14C0 tNone;              // the empty owner is a local here, where 0x14051CD50 has it as its argument
        tNone.p = nullptr;
        Texture_1408E14C0 tCopy(tFound.tShared);
        sub_00000001408E14C0(&tCopy, &tNone);
    }
    return tFound.tShared;
}
struct Game_1407EA880
{
    char aUnknown00000[0x164B8];
    Table_14051CD50 tParticles;             // 0x164B8
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct OwnerArray_14050F9D0;
struct RefPtr_000000014050C840;
void sub_000000014050C840(OwnerArray_14050F9D0* pArray, const RefPtr_000000014050C840* pValue);   // 0x000000014050C840

struct Models_1407D4CC0
{
    char aUnknown000[0xDD8];
    char tParticles[0x18];                  // 0xDD8
};
struct Loader_1407D4CC0
{
    Models_1407D4CC0* pModels;              // 0x00
};

// Loads every particle effect but this one that the "particles" list names, and adds it to the models.
// 0x00000001407D4CC0
void sub_00000001407D4CC0(const char* szPath, void* pUnused, const JsonRef_1407D4CC0& tJson, Loader_1407D4CC0* pLoader)
{
    const JsonIterator it(FindIn(tJson.pValue, "particles"));
    if (it != JsonIterator(Members(tJson.pValue) + tJson.pValue->nCount) && it->value.IsArray())
    {
        const JsonValue* p = it->value.Begin();
        const JsonValue* pEnd = p + it->value.nCount;
        for (; p != pEnd; ++p)
        {
            if (!p->IsObject())
                continue;
            String_140064800 tPath;
            if (!ReadText(p, "path", &tPath))
                continue;
            if (!IsSame(Text_1407D4CC0(szPath).pData, tPath.pData))
            {
                const char* pText = tPath.pData;
                const RefPtr tParticle = reinterpret_cast<Game_1407EA880*>(sub_00000001407EA880())->tParticles.Load((void*)pText);
                sub_000000014050C840(reinterpret_cast<OwnerArray_14050F9D0*>(pLoader->pModels->tParticles), reinterpret_cast<const RefPtr_000000014050C840*>(&tParticle));
            }
        }
    }
}
