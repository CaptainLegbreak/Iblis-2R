// bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetJoinVoiceTokenResponse* GetJoinVoiceTokenResponse_default_instance_;   // 0x0000000141E0FCB0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  channel_uri_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  credentials_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::GetJoinVoiceTokenResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.GetJoinVoiceTokenResponse)
}

// 0x00000001411EF160
bgs::protocol::channel::v2::GetJoinVoiceTokenResponse* bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::New() const {
  return new GetJoinVoiceTokenResponse;
}
