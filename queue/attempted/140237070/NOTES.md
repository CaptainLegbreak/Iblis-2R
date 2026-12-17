
## 2r-lanes0709-esk (esk), 2026-12-17 11:40:52

2 scratch probes both255/265 B. Rawushort shift10+bit1 and actual unsigned-short bitfield representation both optimize to MOV ECX400/TEST[word], whereas retail retains MOVZX EAX,word/SHR AX10/TEST AL1. Source also swaps JSON End-iterator RAX/RDX/RCX roles and string strlenloop loses native alignmentNOP7. Native scalarstring40B construction/copy/ownershipdestructor and fallbackemptyassign recovered. Prior2C5690 same flaglowering family; avoid repeating inert bitfield/type spellings. No originalJSONtypename claim, no manufactured barriers.
