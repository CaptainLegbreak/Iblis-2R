struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 Store_140FCB000;
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

extern const char g_00000001417B37C8[];   // 0x00000001417B37C8

struct Transform_14104E650
{
    const void* pVtbl;                  // 0x00
    Unk140950E60Quat tRotation;         // 0x08
    Matrix_14104E650 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x000000014104E650
static __declspec(noinline) Transform_14104E650* sub_000000014104E650(Transform_14104E650* pThis)
{
    pThis->pVtbl = g_00000001417B37C8;
    pThis->tRotation = g_0000000141D38130;
    pThis->tMatrix.aRows[0] = g_0000000142091C90.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000142091C90.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000142091C90.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000142091C90.aRows[3];
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pThis->pThird = nullptr;
    return pThis;
}

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EF00;   // 0x0000000141E0EF00
extern long long g_0000000141E0EF08;   // 0x0000000141E0EF08
extern void* g_00000001417B3888[];   // 0x00000001417B3888
extern void* g_00000001417B37D8[];   // 0x00000001417B37D8
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F84A20(char* pObject);   // 0x0000000140F84A20

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

struct Registered_140F85800
{
    Registered_140F85800()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0EF00;
            if (!nKey)
                nKey = ((long long)sub_0000000140F84A20((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EF08, this);
        }
    }
};

struct Base_140FA2E70
{
    const void* pVtbl;                // 0x00

    Base_140FA2E70(int nKind);   // 0x0000000140FA2E70
};
extern int g_0000000142621CB0;   // 0x0000000142621CB0

struct Member_140F85800
{
    Transform_14104E650 t;
    Member_140F85800()
    {
        sub_000000014104E650(&t);
        t.pVtbl = g_00000001417B3888;
    }
};

struct Object_140F85800 : Registered_140F85800, Base_140FA2E70
{
    char pad008[0x140 - 0x8];
    Transform_14104E650 t140;               // 0x140
    char pad1B0[0x1B8 - 0x1B0];
    void* p1B8;                             // 0x1B8
    char pad1C0[0x1D0 - 0x1C0];
    void* p1D0;                             // 0x1D0
    Matrix_14104E650 t1D8;                  // 0x1D8
    Matrix_14104E650 t218;                  // 0x218
    void* p258;                             // 0x258

    Object_140F85800();
};

// 0x0000000140F85800
Object_140F85800::Object_140F85800()
    : Base_140FA2E70(g_0000000142621CB0)
{
    sub_000000014104E650(&t140);
    pVtbl = g_00000001417B37D8;
    t140.pVtbl = g_00000001417B3888;
    p1B8 = nullptr;
    p1D0 = nullptr;
    t1D8.aRows[0] = g_0000000142091C90.aRows[0];
    t1D8.aRows[1] = g_0000000142091C90.aRows[1];
    t1D8.aRows[2] = g_0000000142091C90.aRows[2];
    t1D8.aRows[3] = g_0000000142091C90.aRows[3];
    t218.aRows[0] = g_0000000142091C90.aRows[0];
    t218.aRows[1] = g_0000000142091C90.aRows[1];
    t218.aRows[2] = g_0000000142091C90.aRows[2];
    t218.aRows[3] = g_0000000142091C90.aRows[3];
    p258 = nullptr;
}
