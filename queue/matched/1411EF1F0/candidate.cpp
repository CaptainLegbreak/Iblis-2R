// bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::Clear, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// voice_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::VoiceCredentials::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<VoiceCredentials*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(join_type_, mute_reason_);
    if (has_voice_id()) {
      if (voice_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        voice_id_->clear();
      }
    }
    if (has_token()) {
      if (token_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        token_->clear();
      }
    }
    if (has_url()) {
      if (url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        url_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001411EF1F0
void bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_channel_uri()) {
      if (channel_uri_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        channel_uri_->clear();
      }
    }
    if (has_credentials()) {
      if (credentials_ != NULL) credentials_->::bgs::protocol::VoiceCredentials::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
