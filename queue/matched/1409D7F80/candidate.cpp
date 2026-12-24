int sub_000000014014F1F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014014F1F0
void sub_0000000140B53460(const char* szText);   // 0x0000000140B53460

// A resource handle: type and subtype nibbles, then two 11-bit fields.
struct Handle_1409D7F80
{
    unsigned int nType : 4;
    unsigned int nSubtype : 4;
    unsigned int nIndex : 11;
    unsigned int nGeneration : 11;
};

struct Binding_1409D7F80
{
    char aUnknown00[0x0C];
    Handle_1409D7F80 tHandle;           // 0x0C
    unsigned int nSlot;                 // 0x10
    char aUnknown14[4];
};

struct Context_1409D7F80
{
    char aUnknown0000[0x1800];
    Binding_1409D7F80* pBindings;       // 0x1800
    char aUnknown1808[8];
    unsigned int nBindings;             // 0x1810

    Binding_1409D7F80* begin() { return pBindings; }
    Binding_1409D7F80* end() { return pBindings + nBindings; }
};

// Reports every compute-shader SRV binding whose slot is in the unbound mask.
// 0x00000001409D7F80
void sub_00000001409D7F80(Context_1409D7F80* pContext, unsigned long long nUnboundMask)
{
    for (Binding_1409D7F80* pBinding = pContext->begin(); pBinding != pContext->end(); ++pBinding)
    {
        if (nUnboundMask & (1ull << pBinding->nSlot))
        {
            char szMessage[0x400];
            sub_000000014014F1F0(szMessage, "%s firstMip=%d, lastMip=%d, firstArraySlice=%d, lastArraySlice=%d, slot=%d\n", "RW hazard detection: unbound CS SRV",
                                 pBinding->tHandle.nType, pBinding->tHandle.nSubtype, pBinding->tHandle.nIndex,
                                 pBinding->tHandle.nGeneration, pBinding->nSlot);
            sub_0000000140B53460(szMessage);
        }
    }
}
