struct Point_1410322D0
{
    int x;
    int y;

    Point_1410322D0(int nX, int nY) : x(nX), y(nY) {}

    Point_1410322D0 operator*(float fScale) const
    {
        return Point_1410322D0((int)(x * fScale), (int)(y * fScale));
    }
};

struct Object_1410322D0
{
    char _unk0x00[8];
    Point_1410322D0 tSize;                 // 0x08
    Point_1410322D0 tScaled;               // 0x10
    float fScale;                          // 0x18
    int nKeepSize;                         // 0x1C
    char _unk0x20[0x38];
    int nPending;                          // 0x58
};

void sub_0000000141032F50(Object_1410322D0* pObject, int nPending);   // 0x0000000141032F50

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1410322D0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Applies any pending change, then recomputes the scaled size from the size and the scale; a zero scale clears it.
// 0x00000001410322D0
void sub_00000001410322D0(Object_1410322D0* pObject)
{
    DroppedBuffer_1410322D0(3);
    if (pObject->nPending)
    {
        sub_0000000141032F50(pObject, pObject->nPending);
        pObject->nPending = 0;
    }
    if (pObject->fScale == 0.0f)
    {
        pObject->tScaled = Point_1410322D0(0, 0);
        if (pObject->nKeepSize == 0)
            pObject->tSize = Point_1410322D0(0, 0);
    }
    else
    {
        pObject->tScaled = pObject->tSize * (1.0f / pObject->fScale);
    }
}
