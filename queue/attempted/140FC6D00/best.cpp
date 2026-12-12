struct Vec2_140FC6D00
{
    Vec2_140FC6D00() {}
    float x, y;
};

// 0x0000000140FC6D00
Vec2_140FC6D00 sub_0000000140FC6D00(const Vec2_140FC6D00& a, const Vec2_140FC6D00& b)
{
    Vec2_140FC6D00 r;
    r.x = a.x > b.x ? a.x : b.x;
    r.y = a.y > b.y ? a.y : b.y;
    return r;
}
