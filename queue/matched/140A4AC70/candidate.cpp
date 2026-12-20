int sub_0000000140183B50(char* szBuffer, const char* szFormat, ...);   // 0x0000000140183B50
void sub_0000000140BCE050(const char* szText);   // 0x0000000140BCE050

extern const char g_0000000141768900[];   // 0x0000000141768900

// A resource handle: type and subtype nibbles, then two 11-bit fields.
struct Handle_140A4AC70
{
    unsigned int nType : 4;
    unsigned int nSubtype : 4;
    unsigned int nIndex : 11;
    unsigned int nGeneration : 11;
};

struct Binding_140A4AC70
{
    char aUnknown00[0x0C];
    Handle_140A4AC70 tHandle;           // 0x0C
    unsigned int nSlot;                 // 0x10
    char aUnknown14[4];
};

struct Context_140A4AC70
{
    char aUnknown0000[0x1800];
    Binding_140A4AC70* pBindings;       // 0x1800
    char aUnknown1808[8];
    unsigned int nBindings;             // 0x1810

    Binding_140A4AC70* begin() { return pBindings; }
    Binding_140A4AC70* end() { return pBindings + nBindings; }
};

// Reports every compute-shader SRV binding whose slot is in the unbound mask.
// 0x0000000140A4AC70
void sub_0000000140A4AC70(Context_140A4AC70* pContext, unsigned long long nUnboundMask)
{
    for (Binding_140A4AC70* pBinding = pContext->begin(); pBinding != pContext->end(); ++pBinding)
    {
        if (nUnboundMask & (1ull << pBinding->nSlot))
        {
            char szMessage[0x400];
            sub_0000000140183B50(szMessage, g_0000000141768900, "RW hazard detection: unbound CS SRV",
                                 pBinding->tHandle.nType, pBinding->tHandle.nSubtype, pBinding->tHandle.nIndex,
                                 pBinding->tHandle.nGeneration, pBinding->nSlot);
            sub_0000000140BCE050(szMessage);
        }
    }
}
