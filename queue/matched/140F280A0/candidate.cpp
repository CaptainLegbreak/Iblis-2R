// One plane of an image: rows of nPitch bytes starting at pData.
struct ImagePlane_140F280A0
{
    unsigned char* pData;                   // 0x00
    int nRows;                              // 0x08
    unsigned int nPitch;                    // 0x0C

    // The plane narrowed to nRows rows from nRow on; an empty plane stays empty.
    ImagePlane_140F280A0 GetRows(int nRow, int nRows) const
    {
        if (!pData || !this->nRows)
            return { nullptr, 0, 0 };
        return { pData + nPitch * nRow, nRows, nPitch };
    }
};

// The main planes also carry their pixel format.
struct ImageFormatPlane_140F280A0
{
    unsigned char* pData;                   // 0x00
    int nRows;                              // 0x08
    unsigned int nPitch;                    // 0x0C
    int nFormat;                            // 0x10

    // The plane narrowed to nRows rows from nRow on; an empty plane stays empty.
    ImageFormatPlane_140F280A0 GetRows(int nRow, int nRows) const
    {
        if (!pData || !this->nRows)
            return { nullptr, 0, 0, 12 };
        return { pData + nPitch * nRow, nRows, nPitch, nFormat };
    }
};

struct Image_140F280A0
{
    ImageFormatPlane_140F280A0 tMain;       // 0x00
    ImageFormatPlane_140F280A0 tAlpha;      // 0x18
    ImagePlane_140F280A0 tExtra;            // 0x30
    ImagePlane_140F280A0 tAux[7];           // 0x40
};

// Narrows the image to a band of rows: the main planes and the first extra plane to rows [nRow, nRow + nRows) scaled
// by nScale, the auxiliary planes to rows [nAuxRow, nAuxRow + nAuxRows). Empty planes are left empty.
// 0x0000000140F280A0
void sub_0000000140F280A0(Image_140F280A0* pImage, int nAuxRow, int nAuxRows, int nRow, int nRows, int nScale)
{
    int nFirstRow = nRow * nScale;
    int nRowCount = nRows * nScale;

    pImage->tMain = { pImage->tMain.pData + pImage->tMain.nPitch * nFirstRow, nRowCount, pImage->tMain.nPitch, pImage->tMain.nFormat };
    pImage->tAlpha = pImage->tAlpha.GetRows(nFirstRow, nRowCount);
    pImage->tExtra = pImage->tExtra.GetRows(nFirstRow, nRowCount);
    for (int i = 0; i < 7; ++i)
        pImage->tAux[i] = pImage->tAux[i].GetRows(nAuxRow, nAuxRows);
}
