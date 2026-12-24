// bgs::protocol::VoiceCredentials::New, as protoc wrote it in voice_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/voice_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static VoiceCredentials* VoiceCredentials_default_instance_;   // 0x0000000141E10498
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::VoiceCredentials::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  voice_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  token_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  url_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  join_type_ = 0;
  mute_reason_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::VoiceCredentials::VoiceCredentials()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.VoiceCredentials)
}

IBLIS_SHDTOR void bgs::protocol::VoiceCredentials::SharedDtor() {
  if (voice_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete voice_id_;
  }
  if (token_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete token_;
  }
  if (url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete url_;
  }
  if (this != VoiceCredentials_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::VoiceCredentials::~VoiceCredentials() {
  // @@protoc_insertion_point(destructor:bgs.protocol.VoiceCredentials)
  SharedDtor();
}

// 0x00000001412A7250
bgs::protocol::VoiceCredentials* bgs::protocol::VoiceCredentials::New() const {
  return new VoiceCredentials;
}
