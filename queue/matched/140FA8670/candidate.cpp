struct V4 { float x, y, z, w; };
struct Hdr { int magic; int version; float scale; V4 a, b, c; };

// 0x0000000140FA8670
void sub_0000000140FA8670(Hdr* h)
{
    h->magic = 0x46564B50;
    h->version = 1;
    h->scale = 1.0f;
    h->a = V4();
    h->b = V4();
    h->c = V4();
}
