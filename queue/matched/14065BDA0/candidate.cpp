struct Node_14065BDA0 { char pad[0x30]; Node_14065BDA0* pParent; char pad38[0x19]; bool bVisible; };

// 0x000000014065BDA0
bool sub_000000014065BDA0(Node_14065BDA0* pNode)
{
    if (!pNode->bVisible)
        return false;
    if (pNode->pParent && !sub_000000014065BDA0(pNode->pParent))
        return false;
    return true;
}
