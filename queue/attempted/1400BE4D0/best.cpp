// iblis: std:c++17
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
    MemberIterator FindMember(const char* szName);   // 0x0000000140066420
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

// The button a skill is on, and the skills on it.
struct SkillButton
{
    int nButton;                            // 0x00
    int nSkillButton;                       // 0x04
    int nAltSkillButton;                    // 0x08
};
typedef std::array<SkillButton, 6> SkillButtons;
struct ControllerManager
{
    char unk0x0000[0x12EC];
    SkillButtons m_skillButtons;            // 0x12EC

    void ReadSkillButtonMapping(JsonObject tObject);
};

// Reads which controller button each skill button is on.
// No stack cookie in the image: the link saw that JsonValue::FindMember only writes its result.
// 0x00000001400BE4D0
__declspec(safebuffers) void ControllerManager::ReadSkillButtonMapping(JsonObject tObject)
{
    MemberIterator tMapping;
    tMapping = tObject.FindMember("controllerSkillButtonMapping");
    if (tMapping != tObject.MemberEnd())
    {
        m_skillButtons.fill({ 0x1000, -1, -1 });
        const JsonValue& tButtons = tMapping->value[0];
        for (JsonValue* p = tButtons.Begin(), *pEnd = tButtons.End(); p != pEnd; ++p)
        {
            SkillButton tButton = { 0x1000, -1, -1 };
            int nController = -1;
            ReadInt(*p, "controllerButton", nController);
            switch (nController)
            {
            case 0:
                tButton.nButton = 0x1000;
                break;
            case 1:
                tButton.nButton = 0x2000;
                break;
            case 2:
                tButton.nButton = 0x4000;
                break;
            case 3:
                tButton.nButton = 0x8000;
                break;
            case 4:
                tButton.nButton = 0x0200;
                break;
            case 5:
                tButton.nButton = 0x0800;
                break;
            }
            int nSkillButton = -1;
            ReadInt(*p, "skillButton", nSkillButton);
            tButton.nSkillButton = nSkillButton;
            int nAltSkillButton = -1;
            ReadInt(*p, "altSkillButton", nAltSkillButton);
            tButton.nAltSkillButton = nAltSkillButton;
            m_skillButtons[nController] = tButton;
        }
    }
}
