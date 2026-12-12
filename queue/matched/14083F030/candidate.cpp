struct sub_000000014083F030_Object
{
    float x;
    float y;
    float z;
    float w;
    float aRest[20];
    sub_000000014083F030_Object();
};

// 0x000000014083F030
sub_000000014083F030_Object::sub_000000014083F030_Object()
    : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
{
    for (int i = 0; i < 20; ++i)
    {
        aRest[i] = 0.0f;
    }
}
