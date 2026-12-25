// Sets the velocity of the entry that holds pValue to (x, y, 0) and records its speed squared with each component
// clamped to the global limit.
#pragma pack(push,1)
struct Vector2_1400EEF00 { float x, y; };
struct Vector3_1400EEF00 { Vector2_1400EEF00 xy; float z; };
struct Entry_1405A1630 {int unknown;int id;int gap;void* value;Vector3_1400EEF00 velocity;float speedSq;};
#pragma pack(pop)
extern Entry_1405A1630** g_0000000141D23060; // 0x0000000141D23060
extern unsigned long long g_0000000141D23068; // 0x0000000141D23068
extern float g_0000000141D39CC8; // 0x0000000141D39CC8

inline const float& Clamp_1400EEF00(const float& x, const float& lo, const float& hi)
{
    return x < lo ? lo : (hi < x ? hi : x);
}

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// non-original: a one-member struct by value, for the register order.
template <typename T_> struct Hold_1400EEF00 { T_ p; };

static __forceinline float Len(Vector2_1400EEF00 t) { return t.x * t.x + t.y * t.y; }
// 0x00000001400EEF00
void sub_00000001400EEF00(Hold_1400EEF00<void*> p_pValue, int x, int y)
{
    void* pValue = p_pValue.p;
    if (!pValue)
        return;
    auto first = g_0000000141D23060;
    auto last = first + g_0000000141D23068;
    for (; first != last; ++first)
    {
        auto entry = *first;
        if (entry->value == pValue)
        {
            Vector2_1400EEF00 xy = { (float)x, (float)y };
            Vector3_1400EEF00 v = { xy, 0.0f };
            entry->velocity = v;
            float fLimit = g_0000000141D39CC8;
            float fMin = -fLimit;
            float fX = Clamp_1400EEF00(v.xy.x, fMin, fLimit); float fY = Clamp_1400EEF00(v.xy.y, fMin, fLimit);
            float fSq = fX * fX; fSq += fY * fY; entry->speedSq = fSq;
            return;
        }
    }
}
