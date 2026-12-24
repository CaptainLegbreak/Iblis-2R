struct ObjectBounds { char unknown[0x30]; int nMinimum; int nMaximum; };
struct AnimationRecord { char unknown[0xC]; int nFrames; };
struct AnimationState { char unknown[0x448]; AnimationRecord* pRecord; };
struct Unit_000000014010F610 { int nType; char unknown[0x10-4]; ObjectBounds* pObject; char padding[0x78-0x18]; AnimationState* pAnimation; };
struct Object140107760;
void sub_000000014010EBA0(Object140107760* pObject, float fValue); // 0x000000014010EBA0
void sub_000000014010F610(Unit_000000014010F610* pUnit); // 0x000000014010F610
inline int* GetMinimum(Unit_000000014010F610* pUnit) { return pUnit && pUnit->nType == 3 && pUnit->pObject ? &pUnit->pObject->nMinimum : nullptr; }
inline int* GetMaximum(Unit_000000014010F610* pUnit) { return pUnit && pUnit->nType == 3 && pUnit->pObject ? &pUnit->pObject->nMaximum : nullptr; }
inline int GetValue(int* pValue) { return pValue ? *pValue : 0; }
inline int GetFrameCount(Unit_000000014010F610* pUnit) { return pUnit && pUnit->pAnimation && pUnit->pAnimation->pRecord ? pUnit->pAnimation->pRecord->nFrames >> 11 : 0; }
// 0x000000014010C8C0
void sub_000000014010C8C0(Unit_000000014010F610* pUnit, float fValue)
{
    int* pMinimum = GetMinimum(pUnit);
    int nMinimum = -GetValue(pMinimum);
    int* pMaximum = GetMaximum(pUnit);
    int nMaximum = GetValue(pMaximum);
    int nFrames = GetFrameCount(pUnit);
    if (nFrames >= nMinimum && nFrames <= nMaximum)
        sub_000000014010EBA0(reinterpret_cast<Object140107760*>(pUnit), fValue);
    else
        sub_000000014010F610(pUnit);
}
