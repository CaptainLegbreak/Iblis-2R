
#include <cstring>

struct Slot_140E567A0
{
    void* p00;                      // 0x00
    int nKind;                      // 0x08
    unsigned nFlags;                // 0x0C bit 1: read-only
    char pad10[8];                  // 0x10
    void* pData;                    // 0x18
    unsigned nSize;                 // 0x20
    char pad24[4];                  // 0x24
};

struct SlotTable_140E567A0
{
    void* p00;                      // 0x00
    Slot_140E567A0* pSlots;         // 0x08
    unsigned nCount;                // 0x10
};

struct Context_140E567A0
{
    char pad00[0x30];               // 0x00
    unsigned nCount;                // 0x30
};

struct State_140E567A0
{
    void* p00;                      // 0x00
    SlotTable_140E567A0* pTable;    // 0x08
    Context_140E567A0* pContext;    // 0x10
};

#pragma pack(push, 1)
struct Instruction_140E567A0
{
    unsigned char nOpcode;          // 0x00
    short nSlot;                    // 0x01
};
#pragma pack(pop)

// 0x0000000140E567A0
// Clears the slot named by the instruction (unless it is read-only): its size times the context's count for kinds 3
// and up, else its size once.
int sub_0000000140E567A0(State_140E567A0* pState, const Instruction_140E567A0* pInstruction)
{
    SlotTable_140E567A0* pTable = pState->pTable;
    unsigned nSlot = pInstruction->nSlot;
    if (nSlot < pTable->nCount)
    {
        Slot_140E567A0* pEntry = &pTable->pSlots[nSlot];
        if ((unsigned char)~(unsigned char)(pEntry->nFlags >> 1) & 1)
        {
            void* pData = pEntry->pData;
            unsigned nSize = pEntry->nSize;
            unsigned nCount = pEntry->nKind >= 3 ? pState->pContext->nCount : 1;
            if (nSize)
                memset(pData, 0, nCount * nSize);
        }
    }
    return 3;
}
