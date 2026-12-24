struct Unk1408DF570Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 Store_140F46D30;
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

extern const char g_00000001416C61C0[];   // 0x00000001416C61C0

struct Transform_140FCA380
{
    const void* pVtbl;                  // 0x00
    Unk1408DF570Quat tRotation;         // 0x08
    Matrix_140FCA380 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x0000000140FCA380
static __declspec(noinline) Transform_140FCA380* sub_0000000140FCA380(Transform_140FCA380* pThis)
{
    pThis->pVtbl = g_00000001416C61C0;
    pThis->tRotation = g_0000000141C48F50;
    pThis->tMatrix.aRows[0] = g_0000000141FA2680.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000141FA2680.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000141FA2680.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000141FA2680.aRows[3];
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pThis->pThird = nullptr;
    return pThis;
}

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FCD0;   // 0x0000000141D1FCD0
extern long long g_0000000141D1FCD8;   // 0x0000000141D1FCD8
extern void* g_00000001416C6258[];   // 0x00000001416C6258
extern void* g_00000001416C61D0[];   // 0x00000001416C61D0
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140F006F0(char* pObject);   // 0x0000000140F006F0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

struct Registered_140F014D0
{
    Registered_140F014D0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FCD0;
            if (!nKey)
                nKey = ((long long)sub_0000000140F006F0((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FCD8, this);
        }
    }
};

struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_0000000142532150;   // 0x0000000142532150

struct Member_140F014D0
{
    Transform_140FCA380 t;
    Member_140F014D0()
    {
        sub_0000000140FCA380(&t);
        t.pVtbl = g_00000001416C6258;
    }
};

struct Object_140F014D0 : Registered_140F014D0, Base_140F1EB40
{
    char pad008[0x140 - 0x8];
    Transform_140FCA380 t140;               // 0x140
    char pad1B0[0x1B8 - 0x1B0];
    void* p1B8;                             // 0x1B8
    char pad1C0[0x1D0 - 0x1C0];
    void* p1D0;                             // 0x1D0
    Matrix_140FCA380 t1D8;                  // 0x1D8
    Matrix_140FCA380 t218;                  // 0x218
    void* p258;                             // 0x258

    Object_140F014D0();
};

// 0x0000000140F014D0
Object_140F014D0::Object_140F014D0()
    : Base_140F1EB40(g_0000000142532150)
{
    sub_0000000140FCA380(&t140);
    pVtbl = g_00000001416C61D0;
    t140.pVtbl = g_00000001416C6258;
    p1B8 = nullptr;
    p1D0 = nullptr;
    t1D8.aRows[0] = g_0000000141FA2680.aRows[0];
    t1D8.aRows[1] = g_0000000141FA2680.aRows[1];
    t1D8.aRows[2] = g_0000000141FA2680.aRows[2];
    t1D8.aRows[3] = g_0000000141FA2680.aRows[3];
    t218.aRows[0] = g_0000000141FA2680.aRows[0];
    t218.aRows[1] = g_0000000141FA2680.aRows[1];
    t218.aRows[2] = g_0000000141FA2680.aRows[2];
    t218.aRows[3] = g_0000000141FA2680.aRows[3];
    p258 = nullptr;
}
