struct Point { int x, y; };
struct sub_0000000140189160_Node {
    virtual void slot0();
    virtual void slot1();
    virtual void refresh();
    virtual void update();
    virtual void slot4();
    virtual void slot5();
    virtual void tick();
    unsigned char pad[40];
    sub_0000000140189160_Node* pParent;
    unsigned char gap[24];
    bool active;
    sub_0000000140189160_Node** begin;
    unsigned long long count;
    unsigned char gap2[16];
    int width, height;
    float fScale;
    unsigned char gap3[36];
    bool fit;
};
using Widget = sub_0000000140189160_Node;
int sub_00000001400658B0(); // 0x1400658B0
int sub_0000000140065940(); // 0x140065940
void sub_0000000140667E10(Widget*, Point*); // 0x140667E10
float sub_0000000140189160(sub_0000000140189160_Node*); // 0x140189160

// 0x140674AF0
void sub_0000000140674AF0(Widget* widget)
{
    if (widget->fit) {
        int width = sub_00000001400658B0();
        int height = sub_0000000140065940();
        Point origin;
        origin.x = origin.y = 0;
        sub_0000000140667E10(widget, &origin);
        float scale = (widget->pParent ? sub_0000000140189160(widget->pParent) : 1.0f) * widget->fScale;
        Point dimensions = { int(width / scale), int(height / scale) };
        widget->width = dimensions.x;
        widget->height = dimensions.y;
    }
    if (!widget->active)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->active)
            (*it)->refresh();
    }
}
