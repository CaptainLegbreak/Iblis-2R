// bgs::protocol::authentication::v2::client::LogonOptions::Clear, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141288CF0
void bgs::protocol::authentication::v2::client::LogonOptions::Clear() {
  if (_has_bits_[0 / 32] & 39) {
    if (has_auth_token()) {
      if (auth_token_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        auth_token_->clear();
      }
    }
    if (has_user_agent()) {
      if (user_agent_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        user_agent_->clear();
      }
    }
    if (has_device_id()) {
      if (device_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        device_id_->clear();
      }
    }
    if (has_auth_platform()) {
      if (auth_platform_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        auth_platform_->clear();
      }
    }
  }
  clear_additional_id();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
