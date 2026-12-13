struct D2Parent140FBEA90Strc
{
    char pad0x00[0x138];
    void* p138;                         // 0x138
};

struct D2Object140FBEA90Strc
{
    char pad0x00[0x20];
    D2Parent140FBEA90Strc* pParent;     // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

// Returns the object's own value, or its parent's when it has none.
// 0x0000000140FBEA90
void* sub_0000000140FBEA90(D2Object140FBEA90Strc* pObject)
{
    void* p = pObject->p30;
    if (!p)
    {
        p = pObject->pParent->p138;
    }
    return p;
}
