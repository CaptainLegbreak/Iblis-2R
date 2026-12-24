struct Object_1409C8B70
{
    char pad00[0x58];
    int nType;   // 0x58
};

struct Scope_1409C8B70
{
    void* aSlots[0x12];

    Scope_1409C8B70(Object_1409C8B70* pObject);   // 0x00000001409C8440
    ~Scope_1409C8B70();                           // 0x00000001409C8530
};

struct Result_1409C8B70
{
    void* pValue;
};

struct Owner_1409C8B70
{
    Result_1409C8B70 Run(Object_1409C8B70* pObject, void* pContext, Scope_1409C8B70* pScope);   // 0x00000001409C8C80
    void RunIfType148(Object_1409C8B70* pObject, void* pContext);
};

// For objects of type 0x148, builds a scope from the object and runs the worker inside it; the worker's result is dropped.
// 0x00000001409C8B70
void Owner_1409C8B70::RunIfType148(Object_1409C8B70* pObject, void* pContext)
{
    if (pObject->nType == 0x148)
    {
        Scope_1409C8B70 tScope(pObject);
        Run(pObject, pContext, &tScope);
    }
}
