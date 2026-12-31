#include <atomic>
// A shared pointer's counts.
struct RefCount_1407EE260
{
    virtual void* Slot0(unsigned int nFlags);
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) - 1 == 0)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct SharedPtr_1407EE260
{
    void* pObject;                          // 0x00
    RefCount_1407EE260* pRep;               // 0x08
    ~SharedPtr_1407EE260()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Object_0000000140930360;
void sub_00000001401707A0(void* pObject);   // 0x00000001401707A0
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890
void sub_0000000140819CF0(char* pThis);   // 0x0000000140819CF0
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Pair_1407EE260
{
    void* p00;
    void* p08;
    ~Pair_1407EE260() { sub_00000001401707A0(this); }
};
struct Holder_1407EE260
{
    sub_00000001409198E0Strc* p;
    ~Holder_1407EE260()
    {
        if (p)
            sub_00000001409198E0(p);
    }
};
struct Ref_1407EE260
{
    char* p;
    ~Ref_1407EE260() { sub_0000000140819CF0((char*)this); }
};
struct Widget_1407EE260
{
    char a00[0xB0];
    ~Widget_1407EE260() { sub_00000001407E4890((Object_0000000140930360*)this); }
};
struct Last_1407EE260
{
    void* p;
    ~Last_1407EE260()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};
struct Panel_1407EE260
{
    char pad000[0x08];
    SharedPtr_1407EE260 t08;                // 0x008
    SharedPtr_1407EE260 t18;                // 0x018
    Pair_1407EE260 a28[3];                  // 0x028
    Holder_1407EE260 t58;                   // 0x058
    Holder_1407EE260 t60;                   // 0x060
    Ref_1407EE260 a68[3];                   // 0x068
    char pad080[0x60];
    Widget_1407EE260 tE0;                   // 0x0E0
    Widget_1407EE260 t190;                  // 0x190
    char pad240[0x08];
    Widget_1407EE260 t248;                  // 0x248
    Widget_1407EE260 t2F8;                  // 0x2F8
    Widget_1407EE260 t3A8;                  // 0x3A8
    Widget_1407EE260 a458[4];               // 0x458
    char pad718[0x10];
    Last_1407EE260 t728;                    // 0x728
    ~Panel_1407EE260();
};
// 0x00000001407EE260
Panel_1407EE260::~Panel_1407EE260()
{
}
