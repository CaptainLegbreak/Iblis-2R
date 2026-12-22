extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179ABC0[];   // 0x000000014179ABC0
struct Heap_140D05170
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0

struct Base_140D05170
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x88 - 0x08];

    __forceinline Base_140D05170(const char* szName, void* pOwner)
    {
        sub_0000000140666EE0(reinterpret_cast<Object_140666EE0*>(this), szName, pOwner);
    }
};

// A sprite reference: two pointers, set from its name.
struct Sprite_140D05170
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline Sprite_140D05170(const char* szName) : pFirst(nullptr), pSecond(nullptr)
    {
        sub_0000000140663BF0(this, (void*)szName, nullptr);
    }
};

struct Colors_140D05170
{
    float a[6];
};

struct Settings_140D05170 : Base_140D05170
{
    int n88;                                // 0x88
    float f8C;                              // 0x8C
    float f90;                              // 0x90
    float f94;                              // 0x94
    float f98;                              // 0x98
    float f9C;                              // 0x9C
    float fA0;                              // 0xA0

    __forceinline Settings_140D05170(const char* szName, void* pOwner)
        : Base_140D05170(szName, pOwner), n88(3), f8C(0.5f), f90(0.8f), f94(1.0f), f98(0.5f), f9C(0.5f), fA0(0.5f)
    {
        pVtbl = g_000000014179ABC0;
    }
};

struct Object_140D05170 : Settings_140D05170
{
    Sprite_140D05170 tIcon;                 // 0xA8
    int nB8;                                // 0xB8
    Colors_140D05170 tColors;               // 0xBC
    int nD4;                                // 0xD4
    int nD8;                                // 0xD8

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_140D05170*)g_0000000141A87F18)->Alloc(nSize, 4);
    }
    __forceinline Object_140D05170(const char* szName, void* pOwner)
        : Settings_140D05170(szName, pOwner), tIcon("PANEL/duroicon"), nB8(0), tColors(), nD4(0), nD8(0)
    {
    }
};

// Makes the durability icon widget from the game heap: its base with the two arguments, its layout defaults and its sprite.
// 0x0000000140D05170
Object_140D05170* sub_0000000140D05170(void* pUnused, const char* szName, void* pOwner)
{
    return new Object_140D05170(szName, pOwner);
}
