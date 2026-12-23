extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Sets the velocity of the entry that holds pValue to (x, y, 0) and records its speed squared with each component
// clamped to the global limit.
#pragma pack(push,1)
struct Vector2_14010E2C0 { float x, y; };
struct Vector3_14010E2C0 { Vector2_14010E2C0 xy; float z; };
struct Entry_140610610 {int unknown;int id;int gap;void* value;Vector3_14010E2C0 velocity;float speedSq;};
#pragma pack(pop)
extern Entry_140610610** g_0000000141E122A0; // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8; // 0x0000000141E122A8
extern float g_0000000141E28F48; // 0x0000000141E28F48

inline const float& Clamp_14010E2C0(const float& x, const float& lo, const float& hi)
{
    return x < lo ? lo : (hi < x ? hi : x);
}

// 0x000000014010E2C0
void sub_000000014010E2C0(void* pValue, int x, int y)
{
    if (!pValue)
        return;
    auto first = g_0000000141E122A0;
    _ReadWriteBarrier();   // non-original: keeps the two loads apart
    auto last = first + g_0000000141E122A8;
    for (; first != last; ++first)
    {
        auto entry = *first;
        if (entry->value == pValue)
        {
            Vector2_14010E2C0 xy = { (float)x, (float)y };
            Vector3_14010E2C0 v = { xy, 0.0f };
            entry->velocity = v;
            float fLimit = g_0000000141E28F48;
            float fMin = -fLimit;
            float fX = Clamp_14010E2C0(v.xy.x, fMin, fLimit);
            float fY = Clamp_14010E2C0(v.xy.y, fMin, fLimit);
            entry->speedSq = fX * fX + fY * fY;
            return;
            // non-original: uses that leave no code; they only weigh the values for the register allocator
            { bool bUse = false; if (bUse) bUse = (last) != 0; if (v.xy.x) bUse = (pValue) != 0; if (bUse) { _ReadWriteBarrier(); } }
        }
    }
}
