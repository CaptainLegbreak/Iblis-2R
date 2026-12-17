
## 2r-mkh0 (esk), 2026-12-16 18:02:37

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest154B/2diff: temporary shared string pointer lives rsp30 instead of originalrsp40, both its out-pointer LEA and release load. Everything else exactlymatches. Real shared destroy/free-hook protocol reused from verified140614050. Constructor-like1407E4980 must return its outpointer inrax here (labelled prototype difference). Natural by-value member returning String with copy ctor/dtor has same2diff. Extra unused trailing formal params1..4 no effect. String extended16B causedframe30/new9diff, not adopted. Volatile temporary andc++17 no effect. Preserve simple8BString pointer representation and freefunctionbest; home-slot allocator remains open.
