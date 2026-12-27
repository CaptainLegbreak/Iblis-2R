
struct Vec3_1407BB740 { float x, y, z; };
struct Node_1408BC4F0;
struct Component_14058D6E0
{
    Node_1408BC4F0* pNode;                               // 0x00
    int nField08;                              // 0x08
    Vec3_1407BB740 vField0C;                   // 0x0C
    char a18[0x8];
    int n20;                                   // 0x20
};
struct Registry_1404DA110;
Component_14058D6E0* sub_000000014058D6E0(Registry_1404DA110* pRegistry, unsigned int nEntity);   // 0x000000014058D6E0
struct Registry_140522090;
void sub_00000001407C21C0(Registry_140522090* pRegistry, unsigned int nEntity);   // 0x00000001407C21C0
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Ref_1408BC4F0
{
    void* p;

    explicit Ref_1408BC4F0(void* pShared) : p(pShared) {}
    Ref_1408BC4F0(const Ref_1408BC4F0& tOther);
    ~Ref_1408BC4F0();
};
struct Node_1408BC4F0;
Node_1408BC4F0* sub_000000014080AE50(Instance_14152C930* pInstance, void* pKey, Ref_1408BC4F0 tShared);   // 0x000000014080AE50
extern int g_0000000141C1C360;   // 0x0000000141C1C360

enum class State_1407BB740 : unsigned char { Ready = 4 };
struct Resource_1407BB740
{
    char a00[0x8];
    void* pSource;                             // 0x08
    char a10[0xB8];
    // Atomic: the loader (0x1407CE280) takes a use at +0xC4 and changes this byte with locked instructions, `lock cmpxchg`
    // at 0x1407CE415 and `xchg` at 0x1407CE436 and 0x1407CE536. std::atomic's load() puts the value in al, not cl.
    volatile State_1407BB740 nState;            // 0xC8

    void* GetSource() const { return pSource; }
    bool IsLoaded() const { return nState == State_1407BB740::Ready; }
};
struct Request_1407BB740
{
    Resource_1407BB740* pResource;             // 0x00
    Vec3_1407BB740 vField08;                   // 0x08
    int nField14;                              // 0x14
    int nLayer;                                // 0x18
};

inline void* GetSource(const Request_1407BB740& t) { return t.pResource->pSource; }

// Gives the entity its model once the model's file is loaded: 0 when no more may be made in this frame, 1 while the file
// is still loading, 2 when it is done.
// 0x00000001407BB740
int sub_00000001407BB740(Registry_1404DA110* pRegistry, unsigned int nEntity, const Request_1407BB740& tRequest, int bAlways)
{
    if (!bAlways && g_0000000141C1C360 <= 0)
        return 0;
    if (tRequest.pResource->IsLoaded())
    {
        Instance_14152C930* const pInstance = sub_00000001407EA880();
        Node_1408BC4F0* const pNode = sub_000000014080AE50(pInstance, GetSource(tRequest), Ref_1408BC4F0(nullptr));
        if (pNode)
        {
            Component_14058D6E0* const p = sub_000000014058D6E0(pRegistry, nEntity);
            p->pNode = pNode;
            p->vField0C = tRequest.vField08;
            p->nField08 = tRequest.nField14;
            p->n20 = tRequest.nLayer;
        }
        sub_00000001407C21C0(reinterpret_cast<Registry_140522090*>(pRegistry), nEntity);
        --g_0000000141C1C360;
        return 2;
    }
    return 1;
}
