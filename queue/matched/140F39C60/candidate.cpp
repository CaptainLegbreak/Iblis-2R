// Creates an object for the owner and initialises it from the description; destroys and frees it when that fails.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores
extern const char g_00000001416CF020[];   // 0x00000001416CF020
struct Object_140F39C60
{
    virtual void Destroy(int nFlags);
    void* pOwner;                           // 0x08
    void* aFields[7];                       // 0x10
};
bool sub_0000000140FF44F0(Object_140F39C60* pThis, void* pDesc);   // 0x0000000140FF44F0
// 0x0000000140F39C60
Object_140F39C60* sub_0000000140F39C60(void* pOwner, void* pDesc)
{
    Object_140F39C60* pObject;
    if (g_0000000141CF8060)
        pObject = (Object_140F39C60*)g_0000000141CF8060(0x48, 8, 0);
    else
        pObject = (Object_140F39C60*)sub_0000000140771E50(0x48, 8, 0);
    if (!pObject)
        return nullptr;
    pObject->pOwner = pOwner;
    *reinterpret_cast<const void**>(pObject) = g_00000001416CF020;
    for (int i = 0; i < 7; ++i)
        pObject->aFields[i] = nullptr;
    if (sub_0000000140FF44F0(pObject, pDesc))
        return pObject;
    pObject->Destroy(0);
    if (g_0000000141CF8068)
        g_0000000141CF8068(pObject, 0);
    else
        sub_0000000140771F10(pObject, 0);
    return nullptr;
}
