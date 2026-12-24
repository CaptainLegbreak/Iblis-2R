// 0x00000001406461F0
struct Node_1406461F0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char pad8[0x50 - 8];
    bool bEnabled;
    char pad51[0x58 - 0x51];
    Node_1406461F0** ppChildren;
    unsigned long long nChildren;
    char pad68[0x90 - 0x68];
    int nTick;
    char pad94[0x140 - 0x94];

    void UpdateChildren()
    {
        if (bEnabled) {
            Node_1406461F0** it = ppChildren;
            Node_1406461F0** end = it + nChildren;
            for (; it != end; ++it) {
                Node_1406461F0* c = *it;
                if (c->bEnabled)
                    c->Update();
            }
        }
    }
};

struct Owner_1406461F0 : Node_1406461F0 {
    Node_1406461F0 first;
    Node_1406461F0 second;
    void Run();
};

// 0x00000001406461F0
void Owner_1406461F0::Run()
{
    first.Update();
    second.Update();
    int t = nTick;
    Node_1406461F0* a = &first;
    Node_1406461F0* b = &second;
    a->nTick = t;
    b->nTick = t;
    UpdateChildren();
}
