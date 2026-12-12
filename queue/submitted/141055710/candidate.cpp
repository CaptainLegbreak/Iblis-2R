struct sub_0000000141055710_Object
{
    unsigned char aUnknown00[0x60];
    float fInner;
    float fOuter;
};

// 0x0000000141055710
float sub_0000000141055710(const sub_0000000141055710_Object* pObject)
{
    float fArea = pObject->fInner * 12.566371f * pObject->fInner;
    if (pObject->fOuter > 0.0f)
    {
        fArea += pObject->fOuter * 12.566371f * pObject->fOuter;
    }
    return fArea;
}
