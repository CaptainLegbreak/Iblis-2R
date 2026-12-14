// 0x00000001406B59A0
struct Node_1406B59A0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char pad8[0x50 - 8];
    bool bEnabled;
    char pad51[0x58 - 0x51];
    Node_1406B59A0** ppChildren;
    unsigned long long nChildren;
    char pad68[0x90 - 0x68];
    int nTick;
    char pad94[0x140 - 0x94];

    void UpdateChildren()
    {
        if (bEnabled) {
            Node_1406B59A0** it = ppChildren;
            Node_1406B59A0** end = it + nChildren;
            for (; it != end; ++it) {
                Node_1406B59A0* c = *it;
                if (c->bEnabled)
                    c->Update();
            }
        }
    }
};

struct Owner_1406B59A0 : Node_1406B59A0 {
    Node_1406B59A0 first;
    Node_1406B59A0 second;
    void Run();
};

// 0x00000001406B59A0
void Owner_1406B59A0::Run()
{
    first.Update();
    second.Update();
    int t = nTick;
    Node_1406B59A0* a = &first;
    Node_1406B59A0* b = &second;
    a->nTick = t;
    b->nTick = t;
    UpdateChildren();
}
