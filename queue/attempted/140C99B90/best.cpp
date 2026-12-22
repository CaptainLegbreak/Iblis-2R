#include "google/protobuf/repeated_field.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char _unk0x08[0x8];
    int* pUnitData;                         // 0x10
};

// The unit state message (protobuf lite): two optional ints and the item types the unit is.
struct UnitState_140C99B90
{
    void* pVtbl;                                                        // 0x00
    void* pUnknownFields;                                               // 0x08
    unsigned int aHasBits[1];                                           // 0x10
    int nCachedSize;                                                    // 0x14
    int nKind;                                                          // 0x18
    int nSubKind;                                                       // 0x1C
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> tTypes;   // 0x20
};

void sub_0000000140C9A640(UnitState_140C99B90* pState, void* pContext, D2UnitStrc* pUnit);   // 0x0000000140C9A640
int sub_000000014026E6D0(D2UnitStrc* pItem);   // 0x000000014026E6D0
int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980
void sub_0000000140C9A7B0(UnitState_140C99B90* pState, D2UnitStrc* pUnit);   // 0x0000000140C9A7B0
void sub_0000000140C9AC70(UnitState_140C99B90* pState, D2UnitStrc* pUnit);   // 0x0000000140C9AC70

inline int GetKind_140C99B90(D2UnitStrc* pUnit)
{
    int* pData = pUnit->pUnitData;
    if (pUnit->dwUnitType == 4 && pData)
        return *pData;
    return 2;
}

inline void SetKind_140C99B90(UnitState_140C99B90* pState, int nKind)
{
    pState->aHasBits[0] |= 1u;
    pState->nKind = nKind;
}

// 0x0000000140C99B90
void sub_0000000140C99B90(UnitState_140C99B90* pState, void* pContext, D2UnitStrc* pUnit)
{
    sub_0000000140C9A640(pState, pContext, pUnit);
    if (pUnit && pState)
    {
        SetKind_140C99B90(pState, GetKind_140C99B90(pUnit));
        int nSubKind = sub_000000014026E6D0(pUnit);
        pState->aHasBits[0] |= 2u;
        pState->nSubKind = nSubKind;
        for (int nType = 0; nType <= 0x67; ++nType)
        {
            if (sub_0000000140273980(pUnit, nType))
                pState->tTypes.Add(nType);
        }
    }
    sub_0000000140C9A7B0(pState, pUnit);
    sub_0000000140C9AC70(pState, pUnit);
}
