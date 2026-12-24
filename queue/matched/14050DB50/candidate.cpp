// Move-assigns an optional holder: destroys its own value if present, then moves the other's value in and empties the other.

struct Value_14050DB50
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void MoveTo(Value_14050DB50* pDest);
    char aUnk08[0x38];
};

struct Optional_14050DB50
{
    Value_14050DB50 tValue;                     // 0x00
    bool bEngaged;                              // 0x40
};

// 0x000000014050DB50
Optional_14050DB50* sub_000000014050DB50(Optional_14050DB50* pThis, Optional_14050DB50* pOther)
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
