struct V2 { float x, y; V2(float ax, float ay) : x(ax), y(ay) {} };
class Obj {
public:
    char pad[0x48];
    unsigned int w, h;
    V2 GetSize() const;
};

// 0x00000001410C54F0
V2 Obj::GetSize() const
{
    return V2((float)w, (float)h);
}
