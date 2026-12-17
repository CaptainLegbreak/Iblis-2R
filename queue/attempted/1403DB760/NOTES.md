
## 2r-lanes0709-esk (esk), 2026-12-17 13:00:38

Four source-shape probes: switch196, if/else189, type-nonzero first with shared done label175/native176, reordered switch178. Closest175 differs in type EAX/nativeEDX, default branch ordering and missing native MOVRDX,RBX before opaque3AAEE0. Operations match; target calls missing3AAEE0 body and existing EVENT_SetEvent, neither reconstructed. No guessed clobbers. Best175 source retained by matcher; no further grounded probe identified.
