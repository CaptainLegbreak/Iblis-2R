extern "C" void* memcpy(void*, const void*, unsigned long long);
// Self-contained pointer-iterator remove algorithm over callback/user-data pairs.
template<class It, class T> It RemoveValue(It first, It last, const T& value)
{
    for (; first != last; ++first) if (*first == value) break;
    It result = first;
    if (first != last)
        while (++first != last)
            if (!(*first == value)) { *result = *first; ++result; }
    return result;
}
struct D2EventSubscription { void (*pfCallback)(void*,void*,int); void* pUserData; bool operator==(const D2EventSubscription& other) const { return pfCallback == other.pfCallback && pUserData == other.pUserData; } };
struct D2EventVector { D2EventSubscription* pBegin; D2EventSubscription* pEnd; D2EventSubscription* pCapacity; };
struct D2EventOwner { void* pUnknown; D2EventVector* pEvents; };
void sub_00000001401B3D00(void*,void*,int); // 0x00000001401B3D00
// 0x00000001401B1910
void sub_00000001401B1910(D2EventOwner* pOwner)
{
    D2EventVector* pEvents = pOwner->pEvents;
    D2EventSubscription* pOldEnd = pEvents->pEnd;
    const D2EventSubscription removeValue = {sub_00000001401B3D00, nullptr};
    auto* pNewEnd = RemoveValue(pEvents->pBegin, pOldEnd, removeValue);
    if (pNewEnd != pOldEnd)
    {
        auto nTail = reinterpret_cast<char*>(pEvents->pEnd) - reinterpret_cast<char*>(pOldEnd);
        memcpy(pNewEnd, pOldEnd, nTail);
        pEvents->pEnd = reinterpret_cast<D2EventSubscription*>(reinterpret_cast<char*>(pNewEnd)+nTail);
    }
}
