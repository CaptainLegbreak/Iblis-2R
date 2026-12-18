// 0x00000001403E35C0  D2Common\src\DataTbls\FieldTbls.cpp
// From Iblis-Codex's DATATBLS_SetFieldCoordinates (Source/D2Common/DATATBLS/FieldTbls.cpp); D2R's FIELD_ASSERT is
// the shared D2_ASSERT.
#include "D2Assert.h"

struct D2FieldStrc
{
    int nX;     // +0x00
    int nY;     // +0x04
};

// 0x00000001403E35C0
void DATATBLS_SetFieldCoordinates(D2FieldStrc* pField, int nX, int nY)
{
#line 151 "D2Common\\src\\DataTbls\\FieldTbls.cpp"
    D2_ASSERT(pField);

    pField->nX = nX;
    pField->nY = nY;
}
