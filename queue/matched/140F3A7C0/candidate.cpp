struct D2Parent140F3A7C0Strc
{
    char pad0x00[0x138];
    void* p138;                         // 0x138
};

struct D2Object140F3A7C0Strc
{
    char pad0x00[0x20];
    D2Parent140F3A7C0Strc* pParent;     // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

// Returns the object's own value, or its parent's when it has none.
// 0x0000000140F3A7C0
void* sub_0000000140F3A7C0(D2Object140F3A7C0Strc* pObject)
{
    void* p = pObject->p30;
    if (!p)
    {
        p = pObject->pParent->p138;
    }
    return p;
}
