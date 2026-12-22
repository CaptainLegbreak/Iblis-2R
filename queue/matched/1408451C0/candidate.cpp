// iblis: std:c++17
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct String_140088E90
{
    void* a00[11];                          // 0x00

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A string with a 16-character buffer of its own; the capacity's top bit is set while the text is in that buffer.
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    void* aBuffer[2];                       // 0x18, characters

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    __forceinline ~String_000000014005D060()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// The same with a buffer of 0x9A characters.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_140069D50()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000009Aull;
    }
    String_140069D50(const char* pText);   // 0x0000000140069D50
    __forceinline ~String_140069D50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// The constructor at 0x140069D50 again, for the one string the original builds in place.
struct Text_1408451C0 : String_140069D50
{
    __forceinline Text_1408451C0(const char* pText)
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
            sub_000000014005CEC0((String_140035890*)this, nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nCapacity = 0x800000000000009Aull;
            nLength = 0;
            sub_000000014005CEC0((String_140035890*)this, 0);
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
JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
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
__forceinline JsonMember* FindMember(const JsonValue* pObject, const char* szName)
{
    JsonIterator it;
    sub_0000000140069470((JsonObject*)pObject, &it.ptr, szName);
    return it.ptr;
}
struct JsonRef_1408451C0
{
    JsonValue* pValue;                      // 0x00
};

inline void* operator new(unsigned long long, void* p) { return p; }
// Room for the value's text on its way to a small string. The original keeps it in a stack slot of its own, above
// the other strings; the unused room in front stands for the one it doesn't share.
struct Scratch_1408451C0
{
    char aRoom[0xC0];
    union { String_140069D50 tText; };

    __forceinline Scratch_1408451C0() {}
    __forceinline ~Scratch_1408451C0() { tText.~String_140069D50(); }
};
__forceinline String_000000014005D060 GetText(const JsonValue* pValue)
{
    Scratch_1408451C0 tScratch;
    return String_000000014005D060(reinterpret_cast<String_000000014005D060&&>(*new (&tScratch.tText) String_140069D50(pValue->GetString())));
}
__forceinline void Assign(String_140069D50* pOut, String_000000014005D060&& tText)
{
    reinterpret_cast<String_140088E90*>(pOut)->MoveFrom(reinterpret_cast<String_140088E90&>(tText));
}
// Reads a text member; without one the text is empty and the answer is false.
__forceinline bool ReadText(const JsonValue* pObject, const char* szName, String_140069D50* pOut)
{
    JsonIterator it;
    sub_0000000140069470((JsonObject*)pObject, &it.ptr, szName);
    if (it == MemberEnd(pObject) || !it->value.IsString())
    {
        sub_0000000140069E00(pOut, 0, 0);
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
// 0x0000000140BC5FB0
static __declspec(noinline) int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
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
    return !sub_0000000140BC5FB0(pFirst, pSecond);
}

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Resource_14091E930
{
    void Release();   // 0x000000014091E930
};
struct ResourceRef_140834960
{
    Resource_14091E930* p;                  // 0x00

    __forceinline ~ResourceRef_140834960()
    {
        if (p)
            p->Release();
    }
};
struct Manager_140834960
{
    ResourceRef_140834960 Open(const char* szPath);   // 0x0000000140834960
};
__forceinline ResourceRef_140834960 Open(const char* szPath)
{
    return reinterpret_cast<Manager_140834960*>((char*)sub_000000014085BA30() + 0x16328)->Open(szPath);
}
struct Entry_14082D670;
struct Vector_14082D670
{
    void PushBack(const Entry_14082D670& tValue);   // 0x000000014082D670
};
struct Models_1408451C0
{
    char aUnknown000[0xDB8];
    Vector_14082D670 tVariants;             // 0xDB8
};

// 0x0000000140BC6020
static __declspec(noinline) int sub_0000000140BC6020(const char* szFirst, const char* szSecond, unsigned long long nLength)
{
    while (nLength--)
    {
        const char cFirst = *szFirst++;
        const int nFirst = static_cast<unsigned char>(ToLower(cFirst));
        const char cSecond = *szSecond++;
        const int nSecond = static_cast<unsigned char>(ToLower(cSecond));
        if (!nFirst || nFirst != nSecond)
            return nFirst - nSecond;
    }
    return 0;
}

// Whether the text holds the part, whatever its case.
__forceinline bool Contains(const char* szText, const char* szPart, unsigned long long nLength)
{
    if (*szText)
    {
        const char* p = szText;
        do
        {
            if (sub_0000000140BC6020(p, szPart, nLength) == 0)
                return true;
            ++p;
        } while (*p);
    }
    return false;
}

// Loads every resource but this one that the "json" list names and that is a state machine, and adds it to the variants.
// 0x00000001408451C0
void sub_00000001408451C0(const char* szPath, void* pUnused, const JsonRef_1408451C0& tJson, Models_1408451C0** ppModels)
{
    const JsonIterator it(FindMember(tJson.pValue, "json"));
    if (it != JsonIterator(Members(tJson.pValue) + tJson.pValue->nCount) && it->value.IsArray())
    {
        const JsonValue* p = it->value.Begin();
        const JsonValue* pEnd = p + it->value.nCount;
        for (; p != pEnd; ++p)
        {
            if (!p->IsObject())
                continue;
            String_140069D50 tPath;
            if (!ReadText(p, "path", &tPath))
                continue;
            if (!IsSame(Text_1408451C0(szPath).pData, tPath.pData))
            {
                if (Contains(tPath.pData, "_state_machine.json", 19))
                {
                    ResourceRef_140834960 tResource = Open(tPath.pData);
                    (*ppModels)->tVariants.PushBack(reinterpret_cast<const Entry_14082D670&>(tResource));
                }
            }
        }
    }
}
