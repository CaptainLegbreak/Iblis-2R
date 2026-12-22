// bgs::protocol::presence::v1::RichPresenceLocalizationKey::~RichPresenceLocalizationKey, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::presence::v1::RichPresenceLocalizationKey::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::RichPresenceLocalizationKey::~RichPresenceLocalizationKey() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.RichPresenceLocalizationKey)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::RichPresenceLocalizationKey::RichPresenceLocalizationKey() {}

// 0x0000000141193050 thunk vdtor:bgs::protocol::presence::v1::RichPresenceLocalizationKey
