// The path's direction (a float at +0x80) as an int; a null path gives 0.

struct D2DynamicPathStrc
{
    char _unk0x00[0x80];
    float fDirection;                                // +0x80
};

// 0x0000000140341950
int PATH_GetDirection(const struct D2DynamicPathStrc* pPath)
{
    float fDirection;
    if (!pPath)
    {
        fDirection = 0.0f;
    }
    else
    {
        fDirection = pPath->fDirection;
    }
    return static_cast<int>(fDirection);
}
