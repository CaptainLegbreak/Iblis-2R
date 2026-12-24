struct Guid_0000000140B43DB0
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma intrinsic(memcmp)

inline bool IsEqual_0000000140B43DB0(const Guid_0000000140B43DB0& tLeft, const Guid_0000000140B43DB0& tRight)
{
    return !memcmp(&tLeft, &tRight, sizeof(Guid_0000000140B43DB0));
}

extern const Guid_0000000140B43DB0 g_0000000141557A68;   // 0x0000000141557A68
extern const Guid_0000000140B43DB0 g_000000014169B948;   // 0x000000014169B948
extern const Guid_0000000140B43DB0 g_000000014169B938;   // 0x000000014169B938
extern const Guid_0000000140B43DB0 g_000000014169B978;   // 0x000000014169B978

struct Object_0000000140B43DB0
{
    virtual long QueryInterface(const Guid_0000000140B43DB0& tIid, void** ppObject);
    virtual unsigned long AddRef();
};

// COM QueryInterface: the object itself for IUnknown and its primary interface, the sub-objects at +8 and +0x10 for
// the other two; AddRefs on success.
// 0x0000000140B43DB0
long Object_0000000140B43DB0::QueryInterface(const Guid_0000000140B43DB0& tIid, void** ppObject)
{
    if (!ppObject)
        return 0x80070057;
    *ppObject = nullptr;
    if (IsEqual_0000000140B43DB0(tIid, g_0000000141557A68))
        *ppObject = this;
    else if (IsEqual_0000000140B43DB0(tIid, g_000000014169B948))
        *ppObject = this;
    else if (IsEqual_0000000140B43DB0(tIid, g_000000014169B938))
        *ppObject = this ? reinterpret_cast<char*>(this) + 8 : nullptr;
    else if (IsEqual_0000000140B43DB0(tIid, g_000000014169B978))
        *ppObject = this ? reinterpret_cast<char*>(this) + 0x10 : nullptr;
    if (!*ppObject)
        return 0x80004002;
    AddRef();
    return 0;
}
