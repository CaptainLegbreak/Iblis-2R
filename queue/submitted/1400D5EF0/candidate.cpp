// iblis: std:c++17
#include "D2Assert.h"
#include <array>
#include <algorithm>
// RapidJSON's values, as far as they are used here.
template <bool bConst, class T> struct MaybeAddConst { typedef T Type; };
template <class T> struct MaybeAddConst<true, T> { typedef const T Type; };
struct JsonValue;
struct JsonMember;
template <bool bConst>
struct JsonMemberIterator
{
    typedef typename MaybeAddConst<bConst, JsonMember>::Type ValueType;
    typedef JsonMemberIterator<false> NonConstIterator;
    typedef JsonMemberIterator<true> ConstIterator;

    ValueType* ptr_;

    __forceinline JsonMemberIterator() : ptr_() {}
    __forceinline JsonMemberIterator(const NonConstIterator& it) : ptr_(it.ptr_) {}
    __forceinline JsonMemberIterator& operator=(const NonConstIterator& it) { ptr_ = it.ptr_; return *this; }
    __forceinline explicit JsonMemberIterator(ValueType* p) : ptr_(p) {}
    __forceinline bool operator==(ConstIterator that) const { return ptr_ == that.ptr_; }
    __forceinline bool operator!=(ConstIterator that) const { return ptr_ != that.ptr_; }
    __forceinline ValueType* operator->() const { return ptr_; }
};
typedef JsonMemberIterator<false> MemberIterator;
struct JsonValue
{
    union
    {
        int nInt;                           // 0x00
        unsigned int nSize;                 // 0x00
    };
    union
    {
        unsigned long long pElements;       // 0x08
        struct { unsigned short an08[3]; unsigned short nFlags; };   // 0x0E
    };

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(pElements & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + nSize; }
    __forceinline JsonValue& operator[](unsigned int nIndex) const { return Begin()[nIndex]; }
    __forceinline JsonMember* GetMembersPointer() const { return reinterpret_cast<JsonMember*>(pElements & 0xFFFFFFFFFFFFull); }
    __forceinline bool IsInt() const { return (nFlags & 0x20) != 0; }
    __forceinline int GetInt() const { return nInt; }
    MemberIterator FindMember(const char* szName);   // 0x0000000140069470
    // iblis: differs RapidJSON's member function, which returns its iterator through a hidden pointer
    __forceinline MemberIterator MemberEnd();
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
__forceinline MemberIterator JsonValue::MemberEnd() { return MemberIterator(GetMembersPointer() + nSize); }

// A value that is known to be an object.
struct JsonObject
{
    JsonValue& value_;                      // 0x00

    __forceinline JsonObject(JsonValue& tValue) : value_(tValue) {}
    __forceinline JsonObject(const JsonObject& rhs) : value_(rhs.value_) {}
    __forceinline MemberIterator FindMember(const char* szName) const { return value_.FindMember(szName); }
    __forceinline MemberIterator MemberEnd() const { return value_.MemberEnd(); }
};
static __forceinline void ReadInt(JsonValue& tObject, const char* szName, int& nValue)
{
    const JsonMemberIterator<true> t = tObject.FindMember(szName);
    if (t != tObject.MemberEnd() && t->value.IsInt())
        nValue = t->value.GetInt();
}

struct Unit
{
    char unknown[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
struct D2DataTablesStrc
{
    char unk0x0000[0x11F0];
    int nSkills;                            // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pReserved;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// The version of the data tables the local player uses.
static __forceinline unsigned char GetDataVersion()
{
    unsigned char nVersion;
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        nVersion = pUnit ? pUnit->tableIndex : 0;
    }
    else
    {
        nVersion = g_0000000141D67CD0;
    }
    return nVersion ? nVersion : 3;
}
static __forceinline int GetSkillCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nSkills;
}

struct ControllerManager
{
    char unk0x0000[0x140C];
    std::array<std::array<int, 16>, 8> m_defaultButtonSkills;   // 0x140C

    void ReadDefaultClassButtonMapping(JsonObject tObject);
};

// Reads which skill each class has on each button at the start.
// No stack cookie in the image: the link saw that JsonValue::FindMember only writes its result.
// 0x00000001400D5EF0
__declspec(safebuffers) void ControllerManager::ReadDefaultClassButtonMapping(JsonObject tObject)
{
    const unsigned char nVersion = GetDataVersion();
    MemberIterator tMapping;
    tMapping = tObject.FindMember("defaultClassButtonMapping");
    if (tMapping != tObject.MemberEnd())
    {
        int nClass = 0;
        const JsonValue& tClasses = tMapping->value;
        for (JsonValue* pClass = tClasses.Begin(), *pClassEnd = tClasses.End(); pClass != pClassEnd; ++pClass)
        {
            if (nClass < 8)
            {
                for (JsonValue* p = pClass->Begin(), *pEnd = pClass->End(); p != pEnd; ++p)
                {
                    int nButton = -1;
                    ReadInt(*p, "button", nButton);
                    if (nButton > -1 && nButton < 16)
                    {
                    int nSkill = -1;
                    ReadInt(*p, "skill", nSkill);
                    if (nSkill >= 0 && nSkill < GetSkillCount(nVersion))
                        m_defaultButtonSkills[nClass][nButton] = nSkill;
                    }
                }
            }
            ++nClass;
        }
    }
}
