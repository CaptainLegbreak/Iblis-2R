struct Vec3_14066C920 { float x, y, z; };
struct Obj_14066C920
{
    char pad[0x28];
    Vec3_14066C920 vPos;
    Vec3_14066C920 sub_000000014066C920() const;
};

// 0x000000014066C920
Vec3_14066C920 Obj_14066C920::sub_000000014066C920() const
{
    return vPos;
}
