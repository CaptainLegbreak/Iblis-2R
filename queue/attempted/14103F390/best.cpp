struct Vector3_14103F390
{
    float x;
    float y;
    float z;
};

struct PointSet_14103F390
{
    void* pPoints;                  // 0x00
    unsigned int nCount;            // 0x08
};

void sub_000000014103FF20(Vector3_14103F390* pOut, const PointSet_14103F390* pSet);   // 0x000000014103FF20

// Returns the mean of the set's points: their sum divided by the count.
// 0x000000014103F390
Vector3_14103F390 sub_000000014103F390(const PointSet_14103F390* pSet)
{
    Vector3_14103F390 vSum;
    sub_000000014103FF20(&vSum, pSet);
    float fScale = 1.0f / (float)pSet->nCount;
    Vector3_14103F390 vResult;
    vResult.x = fScale * vSum.x;
    vResult.y = fScale * vSum.y;
    vResult.z = fScale * vSum.z;
    return vResult;
}
