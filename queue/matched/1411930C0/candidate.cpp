// bgs::protocol::presence::v1::RichPresenceLocalizationKey::New, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::presence::v1::RichPresenceLocalizationKey::SharedCtor() {
  _cached_size_ = 0;
  program_ = 0u;
  stream_ = 0u;
  localization_id_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::RichPresenceLocalizationKey::RichPresenceLocalizationKey()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.RichPresenceLocalizationKey)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::RichPresenceLocalizationKey::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::RichPresenceLocalizationKey::~RichPresenceLocalizationKey() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.RichPresenceLocalizationKey)
  SharedDtor();
}

// 0x00000001411930C0
bgs::protocol::presence::v1::RichPresenceLocalizationKey* bgs::protocol::presence::v1::RichPresenceLocalizationKey::New() const {
  return new RichPresenceLocalizationKey;
}
