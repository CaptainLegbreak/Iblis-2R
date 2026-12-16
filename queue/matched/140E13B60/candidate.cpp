struct Vector3_140E13B60
{
    float a[3];
};

struct Node_140E13B60
{
    int unk0x00;
    Vector3_140E13B60 vPosition;            // 0x04
};

struct Owner_140E13B60
{
    void* unk0x00;
    Node_140E13B60* pNode;                  // 0x08
};

// Remaps the node's position: each axis takes the chosen source axis, scaled and offset.
// 0x0000000140E13B60
void sub_0000000140E13B60(Owner_140E13B60* pOwner, void* pUnused, const float* pScale, const float* pOffset, const int* pAxes)
{
    Node_140E13B60* pNode = pOwner->pNode;
    float vOld[16];   // the frame holds 16 floats; only the first three are used
    *(Vector3_140E13B60*)vOld = pNode->vPosition;
    pNode->vPosition.a[0] = vOld[pAxes[0]] * pScale[0] + pOffset[0];
    pNode->vPosition.a[1] = vOld[pAxes[1]] * pScale[1] + pOffset[1];
    pNode->vPosition.a[2] = vOld[pAxes[2]] * pScale[2] + pOffset[2];
}
