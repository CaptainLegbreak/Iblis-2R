// Sets up a grid over a box: cell size from the box's largest extent scaled per axis, the box bounds, and the number
// of levels, 1 + (int)powf(extent / cell height, 1 / scale.z).
extern "C" double fabs(double);
#pragma intrinsic(fabs)
extern "C" float __cdecl powf(float x, float y);

static __declspec(noinline) float sub_00000001400AFBD0(float f);

// 0x00000001400AFBD0
static float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}

struct Vector_EDB520
{
    float x;
    float y;
    float z;
};

static __declspec(noinline) Vector_EDB520* sub_0000000140E57250(Vector_EDB520* pOut, const Vector_EDB520* pIn);

// 0x0000000140E57250
static Vector_EDB520* sub_0000000140E57250(Vector_EDB520* pOut, const Vector_EDB520* pIn)
{
    pOut->x = sub_00000001400AFBD0(pIn->x);
    pOut->y = sub_00000001400AFBD0(pIn->y);
    pOut->z = sub_00000001400AFBD0(pIn->z);
    return pOut;
}

struct Box_141044E50
{
    Vector_EDB520 vMin;                 // 0x00
    Vector_EDB520 vMax;                 // 0x0C
};

struct Grid_141044E50
{
    Vector_EDB520 vCell;                // 0x00
    char pad0C[4];
    Vector_EDB520 vMin;                 // 0x10
    char pad1C[4];
    Vector_EDB520 vMax;                 // 0x20
    char pad2C[4];
    int nLevels;                        // 0x30
};

// 0x0000000141044E50
void sub_0000000141044E50(Grid_141044E50* pGrid, const Vector_EDB520* pScale, const Box_141044E50* pBox)
{
    Vector_EDB520 aExtent[1];
    Vector_EDB520& vExtent = aExtent[0];
    vExtent.x = pBox->vMax.x - pBox->vMin.x;
    vExtent.y = pBox->vMax.y - pBox->vMin.y;
    vExtent.z = pBox->vMax.z - pBox->vMin.z;
    alignas(4) char aBuffer[12];
    sub_0000000140E57250((Vector_EDB520*)aBuffer, &vExtent);
    const Vector_EDB520* aAbs = (const Vector_EDB520*)aBuffer;
    float fXY = aAbs->x > aAbs->y ? aAbs->x : aAbs->y;
    float fLargest = fXY > aAbs->z ? fXY : aAbs->z;
    pGrid->vCell.x = fLargest * pScale->x;
    pGrid->vCell.y = fLargest * pScale->y;
    pGrid->vCell.z = pScale->z;
    pGrid->vMin = pBox->vMin;
    pGrid->vMax = pBox->vMax;
    pGrid->nLevels = (int)powf(fLargest / pGrid->vCell.y, 1.0f / pGrid->vCell.z) + 1;
}
