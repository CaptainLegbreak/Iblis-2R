struct Object_140A3B860
{
    char pad00[0x58];
    int nType;   // 0x58
};

struct Scope_140A3B860
{
    void* aSlots[0x12];

    Scope_140A3B860(Object_140A3B860* pObject);   // 0x0000000140A3B130
    ~Scope_140A3B860();                           // 0x0000000140A3B220
};

struct Result_140A3B860
{
    void* pValue;
};

struct Owner_140A3B860
{
    Result_140A3B860 Run(Object_140A3B860* pObject, void* pContext, Scope_140A3B860* pScope);   // 0x0000000140A3B970
    void RunIfType148(Object_140A3B860* pObject, void* pContext);
};

// For objects of type 0x148, builds a scope from the object and runs the worker inside it; the worker's result is dropped.
// 0x0000000140A3B860
void Owner_140A3B860::RunIfType148(Object_140A3B860* pObject, void* pContext)
{
    if (pObject->nType == 0x148)
    {
        Scope_140A3B860 tScope(pObject);
        Run(pObject, pContext, &tScope);
    }
}
