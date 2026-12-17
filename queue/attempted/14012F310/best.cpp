struct ObjectState_14012F310 { char unknown[0x10]; short nBase; char gap[2]; float fTime; int nValue; };
struct Object140128690 { int nType; char unknown[0x10-4]; ObjectState_14012F310* pData; };
void* sub_000000014012F2A0(Object140128690* pObject); // 0x000000014012F2A0
void sub_000000014028DB20(void* pObject, void* pFound); // 0x000000014028DB20
void sub_00000001401300B0(Object140128690* pObject, float fValue); // 0x00000001401300B0
extern "C" float ceilf(float fValue); // 0x00000001415A72F8
inline ObjectState_14012F310* GetObjectState(Object140128690* pObject) { return pObject && pObject->nType == 3 ? pObject->pData : nullptr; }
inline int GetObjectValue(Object140128690* pObject)
{
    ObjectState_14012F310* pData = GetObjectState(pObject);
    int nValue = 0;
    if (pData) nValue = pData->nBase - static_cast<int>(ceilf(pData->fTime / 40.0f));
    return nValue;
}
inline void SetObjectValue(Object140128690* pObject, int nValue)
{
    ObjectState_14012F310* pData = GetObjectState(pObject);
    if (pData) pData->nValue = nValue;
}
// 0x000000014012F310
void sub_000000014012F310(Object140128690* pObject, float fValue)
{
    void* pFound = sub_000000014012F2A0(pObject);
    if (pFound) sub_000000014028DB20(pObject, pFound);
    SetObjectValue(pObject, GetObjectValue(pObject));
    sub_00000001401300B0(pObject, fValue);
}
