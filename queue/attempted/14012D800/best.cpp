struct ObjectBounds { char unknown[0x30]; int nMinimum; int nMaximum; };
struct AnimationRecord { char unknown[0xC]; int nFrames; };
struct AnimationState { char unknown[0x448]; AnimationRecord* pRecord; };
struct Unit_0000000140130B20 { int nType; char unknown[0x10-4]; ObjectBounds* pObject; char padding[0x78-0x18]; AnimationState* pAnimation; };
struct Object140128690;
void sub_00000001401300B0(Object140128690* pObject, float fValue); // 0x00000001401300B0
void sub_0000000140130B20(Unit_0000000140130B20* pUnit); // 0x0000000140130B20
inline int* GetMinimum(Unit_0000000140130B20* pUnit) { return pUnit && pUnit->nType == 3 && pUnit->pObject ? &pUnit->pObject->nMinimum : nullptr; }
inline int* GetMaximum(Unit_0000000140130B20* pUnit) { return pUnit && pUnit->nType == 3 && pUnit->pObject ? &pUnit->pObject->nMaximum : nullptr; }
inline int GetValue(int* pValue) { return pValue ? *pValue : 0; }
inline int GetFrameCount(Unit_0000000140130B20* pUnit) { return pUnit && pUnit->pAnimation && pUnit->pAnimation->pRecord ? pUnit->pAnimation->pRecord->nFrames >> 11 : 0; }
// 0x000000014012D800
void sub_000000014012D800(Unit_0000000140130B20* pUnit, float fValue)
{
    int* pMinimum = GetMinimum(pUnit);
    int nMinimum = -GetValue(pMinimum);
    int* pMaximum = GetMaximum(pUnit);
    int nMaximum = GetValue(pMaximum);
    int nFrames = GetFrameCount(pUnit);
    if (nFrames >= nMinimum && nFrames <= nMaximum)
        sub_00000001401300B0(reinterpret_cast<Object140128690*>(pUnit), fValue);
    else
        sub_0000000140130B20(pUnit);
}
