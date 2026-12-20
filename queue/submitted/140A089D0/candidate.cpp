// FreeType ttgxvar.c: ft_var_get_item_delta (FreeType 2.8 to 2.10), with FT_MulFix and FT_DivFix (ftcalc.c,
// FT_LONG64 build) inlined by LTCG.
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt32;
typedef signed long FT_Fixed;
typedef long long FT_Int64;
typedef unsigned long long FT_UInt64;

#define FT_FIXED_ONE ((FT_Fixed)0x10000)
#define FT_intToFixed(i) ((FT_Fixed)((FT_ULong)(i) << 16))
#define FT_fixedToInt(x) ((FT_Int)(FT_Short)(((FT_UInt32)(x) + 0x8000U) >> 16))
#define NEG_LONG(a) ((FT_Long)((FT_ULong)0 - (FT_ULong)(a)))
#define FT_MOVE_SIGN(x, x_unsigned, s) \
    do { if (x < 0) { x_unsigned = 0U - (x_unsigned); s = -s; } } while (0)

inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    /* this requires arithmetic right shift of signed numbers */
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

inline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN(a_, a, s);
    FT_MOVE_SIGN(b_, b, s);

    q = b > 0 ? ((a << 16) + (b >> 1)) / b : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? NEG_LONG(q_) : q_;
}

typedef struct GX_AxisCoordsRec_
{
    FT_Fixed startCoord;
    FT_Fixed peakCoord;   /* zero means no effect (factor = 1) */
    FT_Fixed endCoord;
} GX_AxisCoordsRec, *GX_AxisCoords;

typedef struct GX_VarRegionRec_
{
    GX_AxisCoords axisList;   /* array of axisCount records */
} GX_VarRegionRec, *GX_VarRegion;

typedef struct GX_ItemVarDataRec_
{
    FT_UInt itemCount;        /* number of delta sets per item         */
    FT_UInt regionIdxCount;   /* number of region indices in this data */
    FT_UInt* regionIndices;   /* array of regionCount indices;         */
                              /* these index `varRegionList'           */
    FT_Short* deltaSet;       /* array of itemCount deltas             */
                              /* use `innerIndex' for this array       */
} GX_ItemVarDataRec, *GX_ItemVarData;

typedef struct GX_ItemVarStoreRec_
{
    FT_UInt dataCount;
    GX_ItemVarData varData;   /* array of dataCount records;     */
                              /* use `outerIndex' for this array */
    FT_UShort axisCount;
    FT_UInt regionCount;      /* total number of regions defined */
    GX_VarRegion varRegionList;
} GX_ItemVarStoreRec, *GX_ItemVarStore;

typedef struct GX_BlendRec_
{
    FT_UInt num_axis;
    FT_Fixed* coords;
    FT_Fixed* normalizedcoords;
} GX_BlendRec, *GX_Blend;

// The face as this function reads it: only the blend.
typedef struct TT_FaceRec_
{
    char unk0x000[0x3D0];
    GX_Blend blend;                         // 0x3D0
} TT_FaceRec, *TT_Face;

// 0x0000000140A089D0
FT_Int ft_var_get_item_delta(TT_Face face, GX_ItemVarStore itemStore, FT_UInt outerIndex, FT_UInt innerIndex)
{
    GX_ItemVarData varData;
    FT_Short* deltaSet;

    FT_UInt master, j;
    FT_Fixed netAdjustment = 0; /* accumulated adjustment */
    FT_Fixed scaledDelta;
    FT_Fixed delta;

    /* See pseudo code from `Font Variations Overview' */
    /* in the OpenType specification.                  */

    varData = &itemStore->varData[outerIndex];
    deltaSet = &varData->deltaSet[varData->regionIdxCount * innerIndex];

    /* outer loop steps through master designs to be blended */
    for (master = 0; master < varData->regionIdxCount; master++)
    {
        FT_Fixed scalar = FT_FIXED_ONE;
        FT_UInt regionIndex = varData->regionIndices[master];

        GX_AxisCoords axis = itemStore->varRegionList[regionIndex].axisList;

        /* inner loop steps through axes in this region */
        for (j = 0; j < itemStore->axisCount; j++, axis++)
        {
            FT_Fixed axisScalar;

            /* compute the scalar contribution of this axis; */
            /* ignore invalid ranges                         */
            if (axis->startCoord > axis->peakCoord || axis->peakCoord > axis->endCoord)
                axisScalar = FT_FIXED_ONE;

            else if (axis->startCoord < 0 && axis->endCoord > 0 && axis->peakCoord != 0)
                axisScalar = FT_FIXED_ONE;

            /* peak of 0 means ignore this axis */
            else if (axis->peakCoord == 0)
                axisScalar = FT_FIXED_ONE;

            /* ignore this region if coords are out of range */
            else if (face->blend->normalizedcoords[j] < axis->startCoord ||
                     face->blend->normalizedcoords[j] > axis->endCoord)
                axisScalar = 0;

            /* calculate a proportional factor */
            else
            {
                if (face->blend->normalizedcoords[j] == axis->peakCoord)
                    axisScalar = FT_FIXED_ONE;
                else if (face->blend->normalizedcoords[j] < axis->peakCoord)
                    axisScalar = FT_DivFix(face->blend->normalizedcoords[j] - axis->startCoord,
                                           axis->peakCoord - axis->startCoord);
                else
                    axisScalar = FT_DivFix(axis->endCoord - face->blend->normalizedcoords[j],
                                           axis->endCoord - axis->peakCoord);
            }

            /* take product of all the axis scalars */
            scalar = FT_MulFix(scalar, axisScalar);

        } /* per-axis loop */

        /* get the scaled delta for this region */
        delta = FT_intToFixed(deltaSet[master]);
        scaledDelta = FT_MulFix(scalar, delta);

        /* accumulate the adjustments from each region */
        netAdjustment = netAdjustment + scaledDelta;

    } /* per-region loop */

    return FT_fixedToInt(netAdjustment);
}
