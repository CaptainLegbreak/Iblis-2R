// Creates an object for the owner and initialises it from the description; destroys and frees it when that fails.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores
extern const char g_00000001417BC600[];   // 0x00000001417BC600
struct Object_140FBDF30
{
    virtual void Destroy(int nFlags);
    void* pOwner;                           // 0x08
    void* aFields[7];                       // 0x10
};
bool sub_00000001410787C0(Object_140FBDF30* pThis, void* pDesc);   // 0x00000001410787C0
// 0x0000000140FBDF30
Object_140FBDF30* sub_0000000140FBDF30(void* pOwner, void* pDesc)
{
    Object_140FBDF30* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_140FBDF30*)g_0000000141DE7268(0x48, 8, 0);
    else
        pObject = (Object_140FBDF30*)sub_00000001407E2F70(0x48, 8, 0);
    if (!pObject)
        return nullptr;
    pObject->pOwner = pOwner;
    *reinterpret_cast<const void**>(pObject) = g_00000001417BC600;
    for (int i = 0; i < 7; ++i)
        pObject->aFields[i] = nullptr;
    if (sub_00000001410787C0(pObject, pDesc))
        return pObject;
    pObject->Destroy(0);
    if (g_0000000141DE7278)
        g_0000000141DE7278(pObject, 0);
    else
        sub_00000001407E3030(pObject, 0);
    return nullptr;
}
