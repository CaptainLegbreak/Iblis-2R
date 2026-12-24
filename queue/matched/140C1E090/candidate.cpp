#include "google/protobuf/repeated_field.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x00000001406C62B0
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
struct UnitState_140C1E090
{
    void* pVtbl;                            // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nKind;                              // 0x18
    int nSubKind;                           // 0x1C
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> tTypes;   // 0x20

    void SetKind(int n)
    {
        aHasBits[0] |= 1u;
        nKind = n;
    }
    void SetSubKind(int n)
    {
        aHasBits[0] |= 2u;
        nSubKind = n;
    }
    void AddType(unsigned int n) { tTypes.Add(n); }
};
void sub_0000000140C1EB40(UnitState_140C1E090* pState, void* pContext, D2UnitStrc* pUnit);   // 0x0000000140C1EB40
// iblis: differs its own unit names the same message and unit types after itself
int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
int IsA(void* pObject, int nType);   // 0x000000014022CD00
void sub_0000000140C1ECC0(UnitState_140C1E090* pState, D2UnitStrc* pUnit);   // 0x0000000140C1ECC0
void sub_0000000140C1F1A0(UnitState_140C1E090* pState, D2UnitStrc* pUnit);   // 0x0000000140C1F1A0

inline int GetKind_140C1E090(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 4 ? (pUnit->pUnitData ? *pUnit->pUnitData : 2) : 2;
}

inline void AddTypes_140C1E090(UnitState_140C1E090* pState, D2UnitStrc* pUnit)
{
    for (int nType = 0; nType <= 0x67; ++nType)
    {
        if (IsA(pUnit, nType))
            pState->AddType(nType);
    }
}

// 0x0000000140C1E090
void sub_0000000140C1E090(UnitState_140C1E090* pState, void* pContext, D2UnitStrc* pUnit)
{
    sub_0000000140C1EB40(pState, pContext, pUnit);
    if (pUnit && pState)
    {
        pState->SetKind(GetKind_140C1E090(pUnit));
        pState->SetSubKind(sub_0000000140227820(pUnit));
        AddTypes_140C1E090(pState, pUnit);
    }
    sub_0000000140C1ECC0(pState, pUnit);
    sub_0000000140C1F1A0(pState, pUnit);
}


