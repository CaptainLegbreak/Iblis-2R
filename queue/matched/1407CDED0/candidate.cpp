struct sub_00000001407CDED0_Object
{
    float x;
    float y;
    float z;
    float w;
    float aRest[20];
    sub_00000001407CDED0_Object();
};

// 0x00000001407CDED0
sub_00000001407CDED0_Object::sub_00000001407CDED0_Object()
    : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
{
    for (int i = 0; i < 20; ++i)
    {
        aRest[i] = 0.0f;
    }
}
