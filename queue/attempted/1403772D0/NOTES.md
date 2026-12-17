
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:25:03

# 0x1403772D0 lane 2r-s48u

Logic matches exactly (assert on owner, type 5 uses owner+0x3630, else sub_140377260(type, owner); walk list by +0x158 comparing +8 to the id).
The only difference: retail keeps the id in r8d across the call to 0x140377260 (LTCG knows that callee leaves r8 alone).
Our build saves it in rbx (push rbx / mov ebx, r8d). That is an LTCG register-allocation difference; source cannot express it.
candidate.cpp is the best attempt.

## 2r-lanes0709-esk (esk), 2026-12-16 20:52:45

Fresh canonical callee audit: verified377260 has THREE arguments (type,game,GUID), not earlier two-argument declaration. Corrected call forwards GUID in R8D. Still109B normalized vs104 original (raw116 dueassertsetup). Callee preservation of GUID remains LTCG/IPRA barrier. Canonical source strongly proves third GUID argument; no false ABI omission adopted.
