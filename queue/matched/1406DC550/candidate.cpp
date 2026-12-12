struct Vec3_1406DC550 { float x, y, z; };
struct Obj_1406DC550
{
    char pad[0x28];
    Vec3_1406DC550 vPos;
    Vec3_1406DC550 sub_00000001406DC550() const;
};

// 0x00000001406DC550
Vec3_1406DC550 Obj_1406DC550::sub_00000001406DC550() const
{
    return vPos;
}
