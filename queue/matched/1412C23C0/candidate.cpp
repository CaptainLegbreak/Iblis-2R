// bgs::protocol::challenge::v1::ChallengeExternalResult::New, as protoc wrote it in challenge_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/challenge_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace challenge {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChallengeExternalResult* ChallengeExternalResult_default_instance_;   // 0x0000000141E10570
}  // namespace v1
}  // namespace challenge
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::challenge::v1::ChallengeExternalResult::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  request_token_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  passed_ = true;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::challenge::v1::ChallengeExternalResult::ChallengeExternalResult()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.challenge.v1.ChallengeExternalResult)
}

// 0x00000001412C23C0
bgs::protocol::challenge::v1::ChallengeExternalResult* bgs::protocol::challenge::v1::ChallengeExternalResult::New() const {
  return new ChallengeExternalResult;
}
