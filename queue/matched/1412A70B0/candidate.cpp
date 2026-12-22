// bgs::protocol::VoiceCredentials::~VoiceCredentials, as protoc wrote it in voice_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/voice_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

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
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::VoiceCredentials::~VoiceCredentials() {
  // @@protoc_insertion_point(destructor:bgs.protocol.VoiceCredentials)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::VoiceCredentials::VoiceCredentials() {}

// 0x00000001412A70B0 thunk vdtor:bgs::protocol::VoiceCredentials
