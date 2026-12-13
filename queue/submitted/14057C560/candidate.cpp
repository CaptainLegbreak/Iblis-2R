// Move-assigns an optional holder: destroys its own value if present, then moves the other's value in and empties the other.

struct Value_14057C560
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void MoveTo(Value_14057C560* pDest);
    char aUnk08[0x38];
};

struct Optional_14057C560
{
    Value_14057C560 tValue;                     // 0x00
    bool bEngaged;                              // 0x40
};

// 0x000000014057C560
Optional_14057C560* sub_000000014057C560(Optional_14057C560* pThis, Optional_14057C560* pOther)
{
    if (pOther != pThis)
    {
        if (pThis->bEngaged)
            pThis->tValue.Destroy(0);
        pThis->bEngaged = false;
        if (pOther->bEngaged)
        {
            pOther->tValue.MoveTo(&pThis->tValue);
            if (pOther->bEngaged)
                pOther->tValue.Destroy(0);
            pOther->bEngaged = false;
            pThis->bEngaged = true;
        }
    }
    return pThis;
}
