// FreeType (src/truetype/ttinterp.c): Ins_SxVTL, with Normalize inlined.
typedef long FT_Pos;
typedef long FT_Long;
typedef int FT_Int;
typedef unsigned int FT_UInt32;
typedef unsigned short FT_UShort;
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_F2Dot14;

struct FT_Vector_1409D5880
{
    FT_Pos x;
    FT_Pos y;
};

FT_UInt32 sub_00000001409D5880(FT_Vector_1409D5880* vector);   // 0x00000001409D5880

struct FT_UnitVector_140A0DEB0
{
    FT_F2Dot14 x;
    FT_F2Dot14 y;
};

struct ExecContext_140A0DEB0
{
    char aPad000[0x18];
    int error;                                  // 0x18
    char aPad01C[0x84 - 0x1C];
    FT_UShort zp1_n_points;                     // 0x84
    char aPad086[0x90 - 0x86];
    FT_Vector_1409D5880* zp1_cur;               // 0x90
    char aPad098[0xC4 - 0x98];
    FT_UShort zp2_n_points;                     // 0xC4
    char aPad0C6[0xD0 - 0xC6];
    FT_Vector_1409D5880* zp2_cur;               // 0xD0
    char aPad0D8[0x218 - 0xD8];
    FT_Byte opcode;                             // 0x218
    char aPad219[0x315 - 0x219];
    FT_Bool pedantic_hinting;                   // 0x315
};

static inline FT_Bool Normalize_140A0DEB0(FT_Pos Vx, FT_Pos Vy, FT_UnitVector_140A0DEB0* R)
{
    FT_Vector_1409D5880 V;
    if (Vx == 0 && Vy == 0)
        return 0;
    V.x = Vx;
    V.y = Vy;
    sub_00000001409D5880(&V);
    R->x = (FT_F2Dot14)(V.x / 4);
    R->y = (FT_F2Dot14)(V.y / 4);
    return 0;
}

// 0x0000000140A0DEB0
FT_Bool sub_0000000140A0DEB0(ExecContext_140A0DEB0* exc, FT_UShort aIdx1, FT_UShort aIdx2, FT_UnitVector_140A0DEB0* Vec)
{
    FT_Long A, B, C;
    FT_Vector_1409D5880* p1;
    FT_Vector_1409D5880* p2;
    FT_Byte opcode = exc->opcode;

    if (aIdx1 >= exc->zp2_n_points || aIdx2 >= exc->zp1_n_points)
    {
        if (exc->pedantic_hinting)
            exc->error = 0x86;
        return 1;
    }

    p1 = exc->zp1_cur + aIdx2;
    p2 = exc->zp2_cur + aIdx1;

    A = p1->x - p2->x;
    B = p1->y - p2->y;

    if (A == 0 && B == 0)
    {
        A = 0x4000;
        opcode = 0;
    }

    if ((opcode & 1) != 0)
    {
        C = B;
        B = A;
        A = -C;
    }

    Normalize_140A0DEB0(A, B, Vec);
    return 0;
}
