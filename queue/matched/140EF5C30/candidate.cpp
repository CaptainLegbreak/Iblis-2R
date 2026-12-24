// Runs one of four virtual conversions on a typed value (kind 1..4 at +0x14), passing
// the value's two fields and the 16-byte result as one-element spans. An unknown kind
// leaves the zeroed result.

struct Span_140EF5C30
{
    void* pData;
    int nCount;
};

struct Result_140EF5C30
{
    unsigned long long a;
    unsigned long long b;
};

struct Converter_140EF5C30
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void Convert4(const Span_140EF5C30& in1, const Span_140EF5C30& in2, const Span_140EF5C30& out) = 0;
    virtual void Convert3(const Span_140EF5C30& in1, const Span_140EF5C30& in2, const Span_140EF5C30& out) = 0;
    virtual void Convert2(const Span_140EF5C30& in1, const Span_140EF5C30& in2, const Span_140EF5C30& out) = 0;
    virtual void Convert1(const Span_140EF5C30& in1, const Span_140EF5C30& in2, const Span_140EF5C30& out) = 0;

    int aValues[2];
    int nPad;
    int nKind;
};

// 0x0000000140EF5C30
Result_140EF5C30 sub_0000000140EF5C30(Converter_140EF5C30* pConverter)
{
    int* pValues = pConverter->aValues;
    Result_140EF5C30 tResult;
    tResult.a = 0;
    tResult.b = 0;
    switch (pConverter->nKind)
    {
    case 1:
        pConverter->Convert1({ pValues, 1 }, { pValues + 1, 1 }, { &tResult, 1 });
        break;
    case 2:
        pConverter->Convert2({ pValues, 1 }, { pValues + 1, 1 }, { &tResult, 1 });
        break;
    case 3:
        pConverter->Convert3({ pValues, 1 }, { pValues + 1, 1 }, { &tResult, 1 });
        break;
    case 4:
        pConverter->Convert4({ pValues, 1 }, { pValues + 1, 1 }, { &tResult, 1 });
        break;
    }
    return tResult;
}
