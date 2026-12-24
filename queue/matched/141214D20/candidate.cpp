// bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::New, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetGameTimeRemainingInfoRequest* GetGameTimeRemainingInfoRequest_default_instance_;   // 0x0000000141E0FEF8
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  game_account_id_ = NULL;
  account_id_ = NULL;
  benefactor_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::GetGameTimeRemainingInfoRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GetGameTimeRemainingInfoRequest)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::SharedDtor() {
  if (benefactor_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete benefactor_id_;
  }
  if (this != GetGameTimeRemainingInfoRequest_default_instance_) {
    delete game_account_id_;
    delete account_id_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::~GetGameTimeRemainingInfoRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GetGameTimeRemainingInfoRequest)
  SharedDtor();
}

// 0x0000000141214D20
bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest* bgs::protocol::account::v1::GetGameTimeRemainingInfoRequest::New() const {
  return new GetGameTimeRemainingInfoRequest;
}
