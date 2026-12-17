
## 2r-lanes0709-esk (esk), 2026-12-17 06:35:47

Four probes. Native193: two full DWORD AND decisions (10 and400000), plus E130 success block before272840 fallback. Flat181 combines mask400010+CMP10 and reverses E130 success branch layout. Labelled memcmp fullvalue helper206 keeps masks but SETNE/test materialization too many bytes. Labelled _ReadWriteBarrier between independent decisions189 keeps separate TEST CL10/BT ECX22, remaining4B missing AND/MOV and block order. Wide-value helper returns u64 same189. Barrier/helper not source-proven and explicitly labelled; not exact and safe to discard. Reused26E130 partial layout and real type getter, primary opaque275FF0 int output contract. Not blocked by inlined body.
