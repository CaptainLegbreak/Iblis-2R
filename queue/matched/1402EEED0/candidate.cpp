struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct D2AiNode { D2AiNode* pNext; D2AiNode* pPrevious; };
struct D2MonsterAiStrc { char unknown[0x50]; D2AiNode* pHead; D2AiNode* pTail; };
struct D2MonsterDataStrc { char unknown[0x30]; D2MonsterAiStrc* pAi; };
struct D2UnitStrc { int dwUnitType; char unknown[0x10-4]; D2MonsterDataStrc* pMonsterData; };
// 0x00000001402EEED0
void sub_00000001402EEED0(void* pUnused, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAi) return;
    D2MonsterAiStrc* pAi = pUnit->pMonsterData->pAi;
    D2AiNode* pNode = pAi->pHead;
    if (!pNode) return;
    if (pNode != pNode->pNext)
    {
        if (pAi->pTail == pNode) pAi->pTail = pNode->pNext;
        pAi->pHead = pNode->pNext;
        pNode->pPrevious->pNext = pNode->pNext;
        pNode->pNext->pPrevious = pNode->pPrevious;
    }
    else { pAi->pTail = nullptr; pAi->pHead = nullptr; }
    sub_000000014075F1C0();
    reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pNode);
}
