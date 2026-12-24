
## 2r-lanes0709-esk (esk), 2026-12-17 13:04:00

Three grounded probes, raw184/native177; normalizer removes7B genuine assert message setup and leaves exactly177 B/7different bytes. All gameplay logic/RNG/table/call bytes match. Residue solely two cold assertion argument instructions reversed: native LEA ECX,[R10+6] then XOR R9D; ours XOR R9D then LEA ECX. Complete actual5-byte FOG_GetReturnAddress private noinline helper freshly EQUAL removes earlier R8/R9 setup-order residue and preserves native R10, but final two instructions still swap. Moving assert into explicit invalid-kind else arm inert. No false exact claim.
