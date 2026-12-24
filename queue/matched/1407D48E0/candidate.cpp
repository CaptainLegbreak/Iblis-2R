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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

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
struct Text_1407D48E0 : String_140064800
{
    __forceinline Text_1407D48E0(const char* pText)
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
struct JsonRef_1407D48E0
{
    JsonValue* pValue;                      // 0x00
};

inline void* operator new(unsigned long long, void* p) { return p; }
// Room for the value's text on its way to a small string. The original keeps it in a stack slot of its own, above
// the other strings; the unused room in front stands for the one it doesn't share.
struct Scratch_1407D48E0
{
    char aRoom[0xC0];
    union { String_140064800 tText; };

    __forceinline Scratch_1407D48E0() {}
    __forceinline ~Scratch_1407D48E0() { tText.~String_140064800(); }
};
__forceinline String_000000014005D040 GetText(const JsonValue* pValue)
{
    Scratch_1407D48E0 tScratch;
    return String_000000014005D040(reinterpret_cast<String_000000014005D040&&>(*new (&tScratch.tText) String_140064800(pValue->GetString())));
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
        sub_00000001400648B0(pOut, 0, 0);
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

struct Texture_1407D48E0;
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
struct TextureRef_1407D48E0
{
    Texture_1407D48E0* p;                   // 0x00

    __forceinline ~TextureRef_1407D48E0()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};
void sub_00000001407DD150();   // 0x00000001407DD150
TextureRef_1407D48E0 sub_00000001407E18A0(const char* szPath, void (*pfnLoad)());   // 0x00000001407E18A0
struct Shared_1407D2660;
struct OwnerArray_1407D2EB0;
void sub_00000001407D2660(OwnerArray_1407D2EB0* pArray, Shared_1407D2660* const& pValue);   // 0x00000001407D2660
struct Models_1407D48E0
{
    char aUnknown000[0xA88];
    char tTextures[0x18];                   // 0xA88
};
struct Loader_1407D48E0
{
    Models_1407D48E0* pModels;              // 0x00
    bool bDecalsOnly;                       // 0x08
};

// Compares the first characters of two texts.
__forceinline int CompareText(const char* szFirst, const char* szSecond, unsigned long long nLength)
{
    while (nLength--)
    {
        const int nFirst = static_cast<unsigned char>(*szFirst++);
        const int nSecond = static_cast<unsigned char>(*szSecond++);
        if (!nFirst || nFirst != nSecond)
            return nFirst - nSecond;
    }
    return 0;
}

// Whether the text holds the part.
__forceinline bool Contains(const char* szText, const char* szPart, unsigned long long nLength)
{
    for (const char* p = szText; *p; ++p)
    {
        if (CompareText(p, szPart, nLength) == 0)
            return true;
    }
    return false;
}

// Loads every texture but this one that the "textures" list names, or only the decals, and adds it to the models.
// 0x00000001407D48E0
void sub_00000001407D48E0(const char* szPath, void* pUnused, const JsonRef_1407D48E0& tJson, Loader_1407D48E0* pLoader)
{
    const JsonIterator it(FindIn(tJson.pValue, "textures"));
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
            if (!IsSame(Text_1407D48E0(szPath).pData, tPath.pData))
            {
                if (!pLoader->bDecalsOnly || Contains(tPath.pData, "/decal/", 7))
                {
                    TextureRef_1407D48E0 tTexture = sub_00000001407E18A0(tPath.pData, sub_00000001407DD150);
                    sub_00000001407D2660(reinterpret_cast<OwnerArray_1407D2EB0*>(pLoader->pModels->tTextures), reinterpret_cast<Shared_1407D2660* const&>(tTexture));
                }
            }
        }
    }
}
