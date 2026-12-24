// bgs::protocol::account::v1::GameAccountSessionNotification::mutable_session_info, as protoc wrote it in account_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameAccountSessionNotification_session_info
#include "bgs/low/pb/client/account_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameSessionUpdateInfo* GameSessionUpdateInfo_default_instance_;   // 0x0000000141E0F8B0
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameSessionUpdateInfo::SharedCtor() {
  _cached_size_ = 0;
  cais_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameSessionUpdateInfo::GameSessionUpdateInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameSessionUpdateInfo)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameSessionUpdateInfo::SharedDtor() {
  if (this != GameSessionUpdateInfo_default_instance_) {
    delete cais_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameSessionUpdateInfo::~GameSessionUpdateInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameSessionUpdateInfo)
  SharedDtor();
}

// 0x000000014120B5B0
::bgs::protocol::account::v1::GameSessionUpdateInfo* bgs::protocol::account::v1::GameAccountSessionNotification::mutable_session_info() {
  set_has_session_info();
  if (session_info_ == NULL) session_info_ = new ::bgs::protocol::account::v1::GameSessionUpdateInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.GameAccountSessionNotification.session_info)
  return session_info_;
}
