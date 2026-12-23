extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Segment { int x, y; char pad[20]; };
struct Object { char pad[0x10]; int width, height; char pad18[0x20]; Segment* segments; unsigned long long count;
    int Bottom(long long i) const { return (unsigned long long)i == count - 1 ? height : segments[i + 1].y; }
    int Right(long long i) const { return (unsigned long long)i == count - 1 ? width : segments[i + 1].x; }
    long long IndexOf(const Segment* p) const { return p - segments; }
    Segment* begin() const { return segments; }
};
// 0x00000001402B2560
void sub_00000001402B2560(Object* self, const Segment* segment, int required, int verticalOnly)
{
    long long index = segment - self->segments;
    int height = self->Bottom(index) - segment->y;
    if (height != required)
    {
        int delta = required - height;
        self->height += delta; { void* pUse; if (self->segments) pUse = 0; else pUse = (void*)(self->segments); if (pUse) { _ReadWriteBarrier(); } }
        for (unsigned long long i = index + 1; i < self->count; ++i)
            self->segments[i].y += delta;
    }
    if (!verticalOnly)
    {
        int width = self->Right(index) - segment->x;
        if (width != required)
        {
            int delta = required - width;
            self->width += delta;
            for (unsigned long long i = index + 1; i < self->count; ++i)
                self->segments[i].x += delta;
        }
    }
}
